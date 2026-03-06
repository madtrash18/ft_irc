/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:48:26 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:48:27 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
# define SERVER_HPP

# include "Client.hpp"
# include "Message.hpp"
# include "Channel.hpp"
# include <string>
# include <vector>
# include <map>
# include <poll.h>


class Server
{
	private:

		int	_serverFd;
		int	_port;
		std::string	_password;

		std::vector<struct pollfd>	_pollfds;
		std::map<int, Client*>	_clients;
		std::map<std::string, Channel*>	_channels;

		bool	_running;

	public:
		Server(int port, const std::string& password);
		~Server();


		void	init();
		void	run();
		void	stop();

	private:
		void	setupSocket();
		void	acceptNewClient();
		void	handleClientData(int fd);
		void	removeClient(int fd);
		void	updatePollEvents();

	//
		void	processMessage(Client* client, const std::string &line);
		void	executeCommand(Client* client, Message &msg);

	//
		void	cmdPASS(Client* client, Message &msg);
		void	cmdNICK(Client* client, Message &msg);
		void	cmdUSER(Client* client, Message &msg);
	//
		void	cmdCAP(Client* client, Message &msg);
		void	cmdPING(Client* client, Message &msg);
		//
		void	cmdQUIT(Client* client, Message &msg);
		//
		void	cmdMODE(Client* client, Message &msg);

		void	cmdPRIVMSG(Client* client, Message &msg);
		void	cmdJOIN(Client* client, Message &msg);
		//.... more
		void	cmdPART(Client* client, Message &msg);

		void	cmdTOPIC(Client* client, Message &msg);
		void	cmdKICK(Client* client, Message &msg);
		void	cmdINVITE(Client* client, Message &msg);
		void	cmdWHO(Client* client, Message &msg);
		void	cmdWHOIS(Client* client, Message &msg);
		void	cmdNAMES(Client* client, Message &msg);
		void	cmdLIST(Client* client, Message &msg);

	//
		Channel*	getChannelByName(const std::string &name);
		Channel*	createChannel(const std::string &name);
		void		removeChannel(const std::string &name);

	//
		bool	isValidNickname(const std::string &nick) const;
		void	sendWelcome(Client* client);
		void	sendAndClose(Client* client, const std::string &message);
		Client*	getClientByNick(const std::string &nickname);
		// void	sendToClient(int fd, const std::string &message);
};





#endif
