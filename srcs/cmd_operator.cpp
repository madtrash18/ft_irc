/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_operator.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:51:23 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:51:24 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Server.hpp"
# include <iostream>
# include <sstream>
# include <cstdlib>

void	Server::cmdKICK(Client* client, Message &msg)
{
	if (msg.getParamCount() < 2)
	{
		client->sendReply(461, "KICK :Not enough parameters");
		return;
	}

	std::string	channelName = msg.getParam(0);
	std::string	targetNick = msg.getParam(1);
	std::string	reason = (msg.getParamCount() > 2) ? msg.getParam(2) : client->getNickname();

	Channel*	channel = getChannelByName(channelName);
	if (!channel)
	{
		client->sendReply(403, channelName + " :No such channel");
		return;
	}

	if (!channel->isOperator(client))
	{
		client->sendReply(482, channelName + " :You're not channel operator");
		return;
	}

	Client*	target = getClientByNick(targetNick);
	if (!target)
	{
		client->sendReply(401, targetNick + " :No such nick/channel");
		return;
	}

	if (!channel->isMember(target))
	{
		client->sendReply(441, targetNick + " " + channelName + " :They aren't on that channel");
		return;
	}

	std::string	kickMsg = client->getPrefix() + " KICK " + channelName + " " + targetNick + " :" + reason;
	channel->broadcast(kickMsg);

	channel->removeMember(target);

	std::cout << " [" << channelName << "] " << targetNick << " kicked by " << \
	client->getNickname() << " (" << reason << ")" << std::endl;

	if (channel->getMemberCount() == 0)
	{
		removeChannel(channelName);
	}

}

void	Server::cmdINVITE(Client* client, Message &msg)
{
	if (msg.getParamCount() < 2)
	{
		client->sendReply(461, "INVITE :Not enough parameters");
		return;
	}

	std::string	targetNick = msg.getParam(0);
	std::string	channelName = msg.getParam(1);

	Channel*	channel = getChannelByName(channelName);
	if (!channel)
	{
		client->sendReply(403, channelName + " :No such channel");
		return;
	}

	if (!channel->isMember(client))
	{
		client->sendReply(442, channelName + " :You're not on that channel");
		return;
	}

	if (channel->isInviteOnly() && !channel->isOperator(client))
	{
		client->sendReply(482, channelName + " :You're not channel operator");
		return;
	}

	Client*	target = getClientByNick(targetNick);
	if (!target)
	{
		client->sendReply(401, targetNick + " :No such nick/channel");
		return;
	}

	if (channel->isMember(target))
	{
		client->sendReply(443, targetNick + " " + channelName + " :is already on channel");
		return;
	}

	channel->addInvite(target);

	client->sendReply(341, targetNick + " " + channelName);

	std::string	inviteMsg = client->getPrefix() + " INVITE " + targetNick + " :" + channelName;
	target->sendMessage(inviteMsg);

	std::cout << " [" << channelName << "] " << targetNick \
			  << " invited by " << client->getNickname() << std::endl;

}

void	Server::cmdMODE(Client* client, Message &msg)
{
	if (msg.getParamCount() < 1)
		return;

	std::string	target = msg.getParam(0);

	if (target[0] != '#' && target[0] != '&')
	{
		if (target == client->getNickname() && msg.getParamCount() > 1)
		{
			client->sendMessage(client->getPrefix() + " MODE " + target + \
			" :" + msg.getParam(1));
		}
		return;
	}
	// 시작점
	Channel* channel = getChannelByName(target);
	if (!channel)
	{
		client->sendReply(403, target + " :No such channel");
		return;
	}

	if (msg.getParamCount() == 1)
	{
		std::string	modes = "+";
		if (channel->isInviteOnly()) modes += "i";
		if (channel->isTopicRestricted()) modes += "t";
		if (!channel->getkey().empty()) modes += "k";
		if (channel->getUserLimit() > 0) modes += "l";

		client->sendReply(324, target + " " + modes);
		return;
	}

	if (!channel->isOperator(client))
	{
		client->sendReply(482, target + " :You're not channel operator");
		return;
	}

	std::string	modes = msg.getParam(1);
	size_t	paramIndex = 2;
	bool	adding = true;

	for (size_t i = 0; i < modes.length(); i++)
	{
		if (modes[i] == '+')
		{
			adding = true;
		}
		else if (modes[i] == '-')
		{
			adding = false;
		}
		else if (modes[i] == 'i')
		{
			channel->setInviteOnly(adding);
			std::string	modeChange = client->getPrefix() + " MODE " + target + " " \
			+ (adding ? "+i" : "-i");
			channel->broadcast(modeChange);
		}
		else if (modes[i] == 't')
		{
			channel->setTopicRestricted(adding);
			std::string	modeChange = client->getPrefix() + " MODE " + target + " " \
			+ (adding ? "+t" : "-t");
			channel->broadcast(modeChange);
		}
		else if (modes[i] == 'k')
		{
			if (adding && msg.getParamCount() > paramIndex)
			{
				std::string	key = msg.getParam(paramIndex++);
				channel->setKey(key);
				std::string	modeChange = client->getPrefix() + " MODE " + target + \
				" +k " +key;
				channel->broadcast(modeChange);
			
			}
			else if(!adding)
			{
				channel->setKey("");
				std::string	modeChange = client->getPrefix() + " MODE " + target + \
				" -k";
				channel->broadcast(modeChange);
			}

		}
		else if (modes[i] == 'l')
		{
			if (adding && msg.getParamCount() > paramIndex)
			{
				int	limit = std::atoi(msg.getParam(paramIndex++).c_str());
				channel->setUserLimit(limit);
				std::ostringstream oss;
				oss << limit;
				std::string	modeChange = client->getPrefix() + " MODE " + target + \
				" +l " + oss.str();
				channel->broadcast(modeChange); 
			}
			else if (!adding)
			{
				channel->setUserLimit(0);
				std::string	modeChange = client->getPrefix() + " MODE " + target + \
				" -l";
				channel->broadcast(modeChange);
			}
		}
		else if (modes[i] == 'o')
		{
			if (msg.getParamCount() > paramIndex)
			{
				std::string	targetNick = msg.getParam(paramIndex++);
				Client*	targetClient = getClientByNick(targetNick);

				if (!targetClient)
				{
					client->sendReply(401, targetNick + " :No such nick/channel");
					continue;
				}

				if (!channel->isMember(targetClient))
				{
					client->sendReply(441, targetNick + " " + target + " :They aren't on that channel");
					continue;
				}

				if (adding)
				{
					channel->addOperator(targetClient);
					std::string	modeChange = client->getPrefix() + " MODE " + target + \
					" +o " + targetNick;
					channel->broadcast(modeChange);
					std::cout << " [" << target << "] " << targetNick << " is now operator (by " << \
					client->getNickname() << ")" << std::endl;
				}
				else
				{
					channel->removeOperator(targetClient);
					std::string	modeChange = client->getPrefix() + " MODE " + target + \
					" -o " + targetNick;
					channel->broadcast(modeChange);
					std::cout << " [" << target << "] " << targetNick << " is no longer operator (by " << \
					client->getNickname() << ")" << std::endl;
				}
			}
		}
	}
}

