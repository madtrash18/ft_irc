/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_info.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 22:35:17 by djang             #+#    #+#             */
/*   Updated: 2026/01/02 22:35:20 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Server.hpp"
# include <iostream>
# include <sstream>

void	Server::cmdWHO(Client* client, Message &msg)
{
	if (msg.getParamCount() < 1)
	{
		client->sendReply(461, "WHO :Not enough parameters");
		return;
	}

	std::string	target = msg.getParam(0);

	if (target[0] == '#' || target[0] == '&')
	{
		Channel* channel = getChannelByName(target);

		if (!channel)
		{
			client->sendReply(403, target + " :No such channel");

			client->sendReply(315, target + " :End of /WHO list");
			return;
		}

		std::vector<Client*> members = channel->getMembers();

		for (std::vector<Client *>::iterator it = members.begin(); \
			it != members.end(); ++it)
		{
			Client*	member = *it;

			std::string	flags = "H";
			if (channel->isOperator(member))
			{
				flags += "@";
			}


			std::string	reply = target + " " + \
								member->getUsername() + " " + \
								member->getHostname() + " " + \
								"server " + \
								member->getNickname() + " " + \
								flags + " :0 " + \
								member->getRealname();

			client->sendReply(352, reply);

		}

		client->sendReply(315, target + " :End of /WHO list");
	}

	else
	{
		Client*	targetClient = getClientByNick(target);

		if (targetClient)
		{
			std::string	channelName = "*";
			
			for (std::map<std::string, Channel*>::iterator it = _channels.begin(); \
				it != _channels.end(); ++it)
			{
				if (it->second->isMember(targetClient))
				{
					channelName = it->first;
					break;
				}
			}

			std::string	flags = "H";

			std::string	reply = channelName + " " + \
								targetClient->getUsername() + " " + \
								targetClient->getHostname() + " " + \
								"server " + \
								targetClient->getNickname() + " " + \
								flags + " :0 " + \
								targetClient->getRealname();

			client->sendReply(352, reply);
		}

		client->sendReply(315, target + " :End of /WHO list");

	}

}

void	Server::cmdWHOIS(Client* client, Message &msg)
{
	if (msg.getParamCount() < 1)
	{
		client->sendReply(431, ":No nickname given");
		return;
	}

	std::string	targetNick = msg.getParam(0);
	Client*	target = getClientByNick(targetNick);

	if (!target)
	{
		client->sendReply(401, targetNick + " :No such nick/channel");
		client->sendReply(318, targetNick + " :End of /WHOIS list");
		return;
	}

	std::string	whoisUser = targetNick + " " + \
							target->getUsername() + " " + \
							target->getHostname() + " * :" + \
							target->getRealname();

	client->sendReply(311, whoisUser);

	std::string	channels;

	for (std::map<std::string, Channel*>::iterator it = _channels.begin();
		it != _channels.end(); ++it)
	{
		Channel* channel = it->second;
		if (channel->isMember(target))
		{
			if (!channels.empty())
			{
				channels += " ";
			}
			if (channel->isOperator(target))
			{
				channels += "@";
			}
			channels += channel->getName();
		}
	}

	if (!channels.empty())
	{
		client->sendReply(319, targetNick + " :" + channels);
	}

	client->sendReply(312, targetNick + " server :IRC server");

	client->sendReply(318, targetNick + " :End of /WHOIS list");

}

void	Server::cmdNAMES(Client *client, Message &msg)
{
	if (msg.getParamCount() < 1)
	{
		for (std::map<std::string, Channel*>::iterator it = _channels.begin(); \
			it != _channels.end(); ++it)
		{
			Channel* channel = it->second;
			std::string	memberList = channel->getMemberList();

			client->sendReply(353, "= " + channel->getName() + " :" + memberList);
		}
		client->sendReply(366, "* :End of /NAMES list");
		return;
	}

	std::string	channelName = msg.getParam(0);
	Channel* channel = getChannelByName(channelName);

	if (!channel)
	{
		client->sendReply(366, channelName + " :End of /NAMES list");
		return;
	}

	std::string	memberList = channel->getMemberList();

	client->sendReply(353, "= " + channelName + " :" + memberList);

	client->sendReply(366, channelName + " :End of /NAMES list");

}

void	Server::cmdLIST(Client* client, Message &msg)
{
	client->sendReply(321, "Channel :Users Name");

	if (msg.getParamCount() > 0)
	{
		std::string	channelName = msg.getParam(0);
		Channel* channel = getChannelByName(channelName);

		if (channel)
		{
			std::ostringstream	oss;
			oss << channel->getMemberCount();

			std::string	topic = channel->getTopic();
			if (topic.empty())
			{
				topic = "No topic";
			}

			client->sendReply(322, channel->getName() + " " + oss.str() + " :" + topic);
		}
	}
	else
	{
		for (std::map<std::string, Channel*>::iterator it = _channels.begin();
			it != _channels.end(); ++it)
		{
			Channel* channel = it->second;
			std::ostringstream	oss;
			oss << channel->getMemberCount();

			std::string	topic = channel->getTopic();
			if (topic.empty())
			{
				topic = "No topic";
			}

			client->sendReply(322, channel->getName() + " " + oss.str() + " :" + topic);
		}

	}

	client->sendReply(323, ":End of /LIST");

}
