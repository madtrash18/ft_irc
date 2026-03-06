/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:49:32 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:49:33 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Server.hpp"
# include <iostream>
# include <cstring>
# include <unistd.h>
# include <sys/socket.h>
# include <netinet/in.h>
# include <arpa/inet.h>
# include <fcntl.h>
# include <cerrno>

# include <sstream>
# include <cstdlib>

Server::Server(int port, const std::string &password)
	: _serverFd(-1), _port(port), _password(password), _running(false) {}

Server::~Server()
{
	for (std::map<int, Client*>::iterator it = _clients.begin(); \
	it != _clients.end(); ++it)
	{
		close(it->first);
		delete it->second;
	}

	for (std::map<std::string, Channel*>::iterator it = _channels.begin(); \
		it != _channels.end(); ++it)
	{
		delete	it->second;
	}

	if (_serverFd != -1)
	{
		close(_serverFd);
	}

}

void	Server::init()
{
	setupSocket();
	std::cout << "Server initialized on port " << _port << std::endl;
}

void	Server::setupSocket()
{
	//
	_serverFd = socket(AF_INET, SOCK_STREAM, 0);
	if (_serverFd == -1)
	{
		throw std::runtime_error("socket() failed");
	}

	//
	int	opt = 1;
	if (setsockopt(_serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		close(_serverFd);
		throw std::runtime_error("setsockopt() failed");
	}
	//
	// int	flags = fcntl(_serverFd, F_GETFL, 0);
	// fcntl(_serverFd, F_SETFL, flags | O_NONBLOCK);

	if (fcntl(_serverFd, F_SETFL, O_NONBLOCK) == -1)
	{
		close(_serverFd);
		throw std::runtime_error("fcntl() failed");
	}

	//
	struct sockaddr_in	addr;
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_port = htons(_port);

	if (bind(_serverFd, (struct sockaddr*)&addr,sizeof(addr)) < 0)
	{
		close(_serverFd);
		throw std::runtime_error("bind() failed");
	}

	//
	if (listen(_serverFd, 10) < 0)
	{
		close(_serverFd);
		throw std::runtime_error("listen() failed");
	}

	//
	struct pollfd	pfd;
	pfd.fd = _serverFd;
	pfd.events = POLLIN;
	pfd.revents = 0;
	_pollfds.push_back(pfd);

}

void	Server::run()
{
	_running = true;
	std::cout << " Server running..." << std::endl;

	while (_running)
	{
		int	poll_count = poll(_pollfds.data(), _pollfds.size(), -1);

		if (poll_count == -1)
		{
			if (errno == EINTR)
			{
				break;
			}
			std::cerr << "poll() failed" << std::endl;
			break;
		}

		for (size_t i = 0; i < _pollfds.size(); i++)
		{
			if (_pollfds[i].revents == 0)
				continue;
			if (_pollfds[i].fd == _serverFd)
			{
				acceptNewClient();
			}
			else if (_pollfds[i].revents & POLLIN)
			{
				handleClientData(_pollfds[i].fd);
			}
			else if (_pollfds[i].revents & POLLOUT)
			{
				Client* client = _clients[_pollfds[i].fd];
				if (client && !client->getSendBuffer().empty())
				{
					std::string buf = client->getSendBuffer();
					int sent = send(_pollfds[i].fd, buf.c_str(), buf.length(), 0);
					if (sent >0)
					{
						client->clearSendBuffer(sent);
					}
					if (client->getSendBuffer().empty())
					{
						_pollfds[i].events = POLLIN;
					}
				}
			}
			else if (_pollfds[i].revents & (POLLERR | POLLHUP))
			{
				removeClient(_pollfds[i].fd);
			}

		}

	}

}

void	Server::acceptNewClient()
{
	struct sockaddr_in	client_addr;
	socklen_t	addr_len = sizeof(client_addr);

	int	client_fd = accept(_serverFd, (struct sockaddr*)&client_addr, &addr_len);
	if (client_fd < 0)
	{
		return ;
	}

	// int	flags = fcntl(client_fd, F_GETFL, 0);
	// fcntl(client_fd, F_SETFL, flags | O_NONBLOCK);

	if (fcntl(client_fd, F_SETFL, O_NONBLOCK) == -1)
	{
		close(client_fd);
		return;
	}

	Client* client = new Client(client_fd);
	client->setHostname(inet_ntoa(client_addr.sin_addr));
	_clients[client_fd] = client;

	struct pollfd	pfd;
	pfd.fd = client_fd;
	pfd.events = POLLIN;
	pfd.revents = 0;
	_pollfds.push_back(pfd);

	std::cout << " New client connected (fd: " << client_fd << ")" << std::endl;

}

void	Server::handleClientData(int fd)
{
	Client*	client = _clients[fd];
	if (!client)
		return ;
	
	char	buffer[1024];
	int		bytes_read = recv(fd, buffer, sizeof(buffer) - 1, 0);

	if (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		client->appendRecvBuffer(std::string(buffer));

		while (client->hasCompleteMessage())
		{
			std::string	line = client->extractMessage();
			std::cout << "← [" << fd << "] " << line << std::endl;
			processMessage(client, line);

			if(_clients.find(fd) == _clients.end())
			{
				updatePollEvents();//
				return;
			}
		}

		// 문제 코드
		// if (!client->getSendBuffer().empty())
		// {
		// 	for (size_t i = 0; i < _pollfds.size(); i++)
		// 	{
		// 		if (_pollfds[i].fd == fd)
		// 		{
		// 			_pollfds[i].events = POLLIN | POLLOUT;
		// 			break;
		// 		}
		// 	}
		// }
		updatePollEvents();
	}

	else if (bytes_read == 0)
	{
		std::cout << " Client disconnected (fd: " << fd << ")" << std::endl;
		removeClient(fd);
	}

	else
	{
		if (errno != EAGAIN && errno != EWOULDBLOCK)
		{
			std::cerr << "recv() error" << std::endl;
			removeClient(fd);
		}
	}

}

void	Server::updatePollEvents()
{
	for (size_t i = 0; i < _pollfds.size(); i++)
	{
		if (_pollfds[i].fd == _serverFd)
			continue;

		std::map<int, Client*>::iterator it = _clients.find(_pollfds[i].fd);
		if (it != _clients.end())
		{
			Client*	client = it->second;

			if (!client->getSendBuffer().empty())
			{
				_pollfds[i].events = POLLIN | POLLOUT;
			}
			else
			{
				_pollfds[i].events = POLLIN;
			}
		}
	}
}

void	Server::removeClient(int fd)
{
	Client*	client = NULL;

	if (_clients.find(fd) != _clients.end())
	{
		client = _clients[fd];

		for (std::map<std::string, Channel*>::iterator it = _channels.begin(); \
			it != _channels.end(); )
		{
			Channel* channel = it->second;

			if (channel->isMember(client))
			{
				std::string	quitMsg = client->getPrefix() + " QUIT :Client disconnected";
				channel->broadcast(quitMsg, client);

				channel->removeMember(client);

				if (channel->getMemberCount() == 0)
				{
					std::string	channelName = it->first;
					++it;
					removeChannel(channelName);
					continue;
				}
			}
			++it;
		}

		delete	client;
		_clients.erase(fd);
	}

	// if (_clients.find(fd) != _clients.end())
	// {
	// 	delete _clients[fd];
	// 	_clients.erase(fd);
	// }

	for (std::vector<struct pollfd>::iterator it = _pollfds.begin(); \
	it != _pollfds.end(); ++it)
	{
		if (it->fd == fd)
		{
			_pollfds.erase(it);
			break;
		}
	}
	// std::cout << " Client disconnected (fd: " << fd << ")" << std::endl;
	close(fd);
}

void	Server::processMessage(Client* client, const std::string &line)
{
	Message	msg;
	msg.parse(line);

	//msg.print();

	executeCommand(client, msg);
}

void	Server::executeCommand(Client* client, Message &msg)
{
	std::string	cmd = msg.getCommand();

	for (size_t i = 0; i < cmd.length(); i++)
	{
		cmd[i] = std::toupper(cmd[i]);
	}

	if (cmd == "PASS")
	{
		cmdPASS(client, msg);
	}
	else if (cmd == "NICK")
	{
		cmdNICK(client, msg);
	}
	else if (cmd == "USER")
	{
		cmdUSER(client, msg);
	}
	//
	else if (cmd == "CAP")
	{
		cmdCAP(client, msg);
	}
	else if (cmd == "PING")
	{
		cmdPING(client, msg);
	}
	//
	else if (cmd == "QUIT")
	{
		cmdQUIT(client, msg);
		return;
	}


	//
	else if (!client->isRegistered())
	{
		client->sendReply(451, ":You have not registered");
	}
	//
	else if (cmd == "MODE")
	{
		cmdMODE(client, msg);
	}
	//
	else if (cmd == "PRIVMSG")
	{
		cmdPRIVMSG(client, msg);
	}
	else if (cmd == "JOIN")
	{
		cmdJOIN(client, msg);
	}
	//
	else if (cmd == "PART")
	{
		cmdPART(client, msg);
	}
	else if (cmd == "TOPIC")
	{
		cmdTOPIC(client, msg);
	}
	else if (cmd == "KICK")
	{
		cmdKICK(client, msg);
	}
	else if (cmd == "INVITE")
	{
		cmdINVITE(client, msg);
	}
	else if (cmd == "WHO")
	{
		cmdWHO(client, msg);
	}
	else if (cmd == "WHOIS")
	{
		cmdWHOIS(client, msg);
	}
	else if (cmd == "NAMES")
	{
		cmdNAMES(client, msg);
	}
	else if (cmd == "LIST")
	{
		cmdLIST(client, msg);
		// 시그널 처리 부터
	}

	else
	{
		client->sendReply(421, cmd + " :Unkwon command");
	}

}

Channel*	Server::getChannelByName(const std::string &name)
{
	std::map<std::string, Channel*>::iterator it = _channels.find(name);
	if (it != _channels.end())
	{
		return it->second;
	}
	return NULL;
}

Channel*	Server::createChannel(const std::string &name)
{
	Channel*	channel = new Channel(name);
	_channels[name] = channel;
	std::cout << " Channel created: " << name << std::endl;
	return channel;
}

void	Server::removeChannel(const std::string &name)
{
	std::map<std::string, Channel*>::iterator it = _channels.find(name);
	if (it != _channels.end())
	{
		delete it->second;
		_channels.erase(it);
		std::cout << " Channel removed: " << name << std::endl;
	}
}

void	Server::stop()
{
	_running = false;

	std::cout << std::endl;
	std::cout << " Shutting down server..." << std::endl;

	for (std::map<int, Client*>::iterator it = _clients.begin(); \
		it != _clients.end(); ++it)
	{
		Client*	client = it->second;

		for (std::map<std::string, Channel*>::iterator chanIt = _channels.begin(); \
			chanIt != _channels.end(); ++chanIt)
		{
			Channel* channel = chanIt->second;
			if (channel->isMember(client))
			{
				std::string	quitMsg = client->getPrefix() + " QUIT :Server shutting down";
				channel->broadcast(quitMsg, client);
			}
		}
		client->sendMessage("ERROR :Server shutting down");
	}
	std::cout << " All clients notified." << std::endl;
}




void	Server::sendWelcome(Client* client)
{
	// if (!_password.empty() && !client->isPasswordVerified())
	// {
	// 	sendAndClose(client, "ERROR :Password required");
	// 	return;
	// }
	std::string	nick = client->getNickname();
	std::string	user = client->getUsername();
	std::string	host = client->getHostname();

	client->sendReply(001, ":Welcome to the IRC Network " + nick + "!" + user + "@" + host);

	client->sendReply(002, ":Your host is server, running version 1.0");

	client->sendReply(003, ":This server was created " + std::string(__DATE__));

	client->sendReply(004, "server 1.0 o o");

	std::cout << " Client fd:" << client->getFd() << " - Registration complete!" << std::endl;



}

void	Server::sendAndClose(Client* client, const std::string &message)
{
	std::string	msg = message;
	if (msg.find("\r\n") == std::string::npos)
	{
		msg += "\r\n";
	}
	send(client->getFd(), msg.c_str(), msg.length(), 0);
	removeClient(client->getFd());
}


bool	Server::isValidNickname(const std::string &nick) const
{
	if (nick.empty() || nick.length() > 9)
		return false;

	char	first = nick[0];
	if (!std::isalpha(first) && first != '_' && first != '[' && \
		first != ']' && first != '{' && first != '}' && \
		first != '\\' && first != '|')
		return false;
	
	for (size_t i = 1; i < nick.length(); i++)
	{
		char c = nick[i];
		if (!std::isalnum(c) && c != '_' && c != '-' && \
			c != '[' && c != ']' && c != '{' && c != '}' && \
			c != '\\' && c != '|')
			return false;
	}
	return true;
}


Client*	Server::getClientByNick(const std::string &nickname)
{
	for (std::map<int, Client*>::iterator it =_clients.begin(); \
	it != _clients.end(); ++it)
	{
		if (it->second->getNickname() == nickname)
		{
			return it->second;
		}
	}
	return NULL;
}
