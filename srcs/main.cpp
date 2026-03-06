/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:49:22 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:49:24 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Server.hpp"
# include <iostream>
# include <cstdlib>
# include <csignal>

Server*	g_server = NULL;


void	signalHandler(int signum)
{
	std::cout << std::endl;
	std::cout << "Signal " << signum << " received. Shutting down server..." \
	<< std::endl;

	if (g_server)
	{
		g_server->stop();
	}
}


int	main(int argc, char **argv)
{
	if (argc != 3)
	{
		std::cerr << "Usage: ./ircserv <port> <password>" << std::endl;
		return 1;
	}

	int	port = std::atoi(argv[1]);
	std::string	password = argv[2];

	if (port < 1024 || port > 65535)
	{
		std::cerr << "Error: Invaild port number" << std::endl;
		return 1;
	}

	try
	{
		Server	server(port, password);
		g_server = &server;

		signal(SIGINT, signalHandler);
		signal(SIGTERM, signalHandler);
		signal(SIGQUIT, signalHandler);


		server.init();
		server.run();

		std::cout << "Server stopped gracefully." << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}
	
	return 0;
}
