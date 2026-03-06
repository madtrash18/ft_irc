/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_message.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:51:12 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:51:13 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Server.hpp"
# include <iostream>

void	Server::cmdPRIVMSG(Client* client, Message& msg)
{
    if (msg.getParamCount() < 1)
	{
		client->sendReply(411, ":No recipient given (PRIVMSG)");
		return ;
	}

	if (msg.getParamCount() < 2)
	{
		client->sendReply(412, ":No text to send");
		return;
	}

	std::string	target = msg.getParam(0);
	std::string	text = msg.getParam(1);

	if (target[0] == '#' || target[0] == '&')
	{
		Channel*	channel = getChannelByName(target);

		if (!channel)
		{
			client->sendReply(403, target + " :No such channel");
			return;
		}

		if (!channel->isMember(client))
		{
			client->sendReply(442, target + " :Yor're not on that channel");
			return;
		}

		std::string	message = client->getPrefix() + " PRIVMSG " + target + " :" + text;
		channel->broadcast(message, client);
		std::cout << " [" << target << "] <" << client->getNickname() \
				  << "> " << text << std::endl;
	}
	else
	{
		Client*	targetClient = getClientByNick(target);

		if (!targetClient)
		{
			client->sendReply(401, target + " :NO such nick/channel");
			return;
		}

		std::string	message = client->getPrefix() + " PRIVMSG " + target + " :" + text;
		targetClient->sendMessage(message);
		std::cout << " [PM] " << client->getNickname() << " -> " << target << ": " << text << std::endl;
	}


}

