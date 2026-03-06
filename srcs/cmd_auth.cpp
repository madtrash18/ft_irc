/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_auth.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:50:39 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:50:40 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Server.hpp"
# include <iostream>
# include <sys/socket.h>

void	Server::cmdPASS(Client* client, Message& msg)
{
    if (client->isRegistered())
	{
		client->sendReply(462, ":You may not reregister");
		return;
	}

	if (msg.getParamCount() < 1)
	{
		client->sendReply(461, "PASS :NOT enough parameters");
		return;
	}

	std::string	password = msg.getParam(0);
	if (password != _password)
	{
		int	fd = client->getFd();

		client->sendReply(464, ":Password incorrect");
		client->sendMessage("ERROR :Closing connection: Password incorrect");

		std::string	buf = client->getSendBuffer();
		if (!buf.empty())
		{
			send(fd, buf.c_str(), buf.length(), 0);
		}
		
		std::cout << " Client fd:" << fd \
		<< " - password incorrect, closing connection" << std::endl; 

		removeClient(fd);
		return;
	}

	client->setPasswordVerified(true);
	std::cout << " Client fd:" << client->getFd() << " - password acceptd" << std::endl;
}

void	Server::cmdNICK(Client* client, Message& msg)
{
    if (msg.getParamCount() < 1)
	{
		client->sendReply(431, ":No nickname given");
		return;
	}

	if (!_password.empty() && !client->isPasswordVerified())
	{
		client->sendReply(464, ":Password required");
		return;
	}


	std::string	newNick = msg.getParam(0);

	if (!isValidNickname(newNick))
	{
		client->sendReply(432, newNick + " :Erroneous nickname");
		return;
	}

	Client*	existing = getClientByNick(newNick);
	if (existing && existing != client)
	{
		client->sendReply(433, newNick + " :Nickname is already in use");
		return;
	}

	std::string	oldNick = client->getNickname();
	if (!oldNick.empty())
	{
		std::string	notification = ":" + client->getPrefix() + " NICK :" + newNick;

		client->sendMessage(notification);

		//TODO
	}

	client->setNickname(newNick);
	std::cout << " Client fd:" << client->getFd() << " - Nickname set to: " << \
	newNick << std::endl;

	if (client->isRegistered())
	{
		sendWelcome(client);
	}

}

void	Server::cmdUSER(Client* client, Message& msg)
{
    if (client->isRegistered())
	{
		client->sendReply(462, "You may not reregister");
		return;
	}

	if (msg.getParamCount() < 4)
	{
		client->sendReply(461, "USER :Not enough parameters");
		return;
	}

	if (!_password.empty() && !client->isPasswordVerified())
	{
		client->sendReply(464, ":Password required");
		return;
	}

	std::string	username = msg.getParam(0);
	// mode(1)와 unused(2)는 무시
	std::string	realname = msg.getParam(3);

	client->setUsername(username);
	client->setRealname(realname);

	std::cout << " Client fd:" << client->getFd() \
			  << " - Username: " << username \
			  << ", Realname: " << realname << std::endl;

	//  std::cout << "[DEBUG] isRegistered: " << client->isRegistered() << std::endl;
	if (client->isRegistered())
	{
		sendWelcome(client);
	}
}

void	Server::cmdCAP(Client* client, Message &msg)
{
	if (msg.getParamCount() > 0 && msg.getParam(0) == "LS")
	{
		client->sendMessage(":server Cap * LS :");
	}
	else if (msg.getParamCount() > 0 && msg.getParam(0) == "END")
	{

	}
}

void	Server::cmdPING(Client* client, Message &msg)
{
	if (msg.getParamCount() > 0)
	{
		std::string	token = msg.getParam(0);
		client->sendMessage(":server PONG server :" + token);
	}
	else
	{
		client->sendMessage(":server PONG server :server");
	}
}

void	Server::cmdQUIT(Client* client, Message &msg)
{
	std::string	reason = (msg.getParamCount() > 0) ? msg.getParam(0) : "Client quit";

	for (std::map<std::string, Channel*>::iterator it = _channels.begin(); \
		it != _channels.end(); ++ it)
	{
		Channel* channel = it->second;

		if (channel->isMember(client))
		{
			std::string	quitMsg = client->getPrefix() + " QUIT :" + reason;
			channel->broadcast(quitMsg, client);
		}
	}

	client->sendMessage("ERROR :Closing connection: " + reason);

	std::cout << " Client " << client->getNickname() << " quit: " << reason << std::endl;

	removeClient(client->getFd());

}
