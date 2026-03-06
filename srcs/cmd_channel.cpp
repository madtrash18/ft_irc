/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_channel.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:51:02 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:51:03 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Server.hpp"
# include <iostream>


void	Server::cmdJOIN(Client* client, Message& msg)
{
    if (msg.getParamCount() < 1)
	{
		client->sendReply(461, "JOIN :Not enough parameters");
		return;
	}
	
	std::string	channelName = msg.getParam(0);
	std::string	key = (msg.getParamCount() > 1 ? msg.getParam(1) : "");

	if (channelName.empty() || \
		(channelName[0] != '#' && channelName[0] != '&'))
	{
		client->sendReply(403, channelName + " :No such channel");
		return;
	}

	Channel* channel = getChannelByName(channelName);
	bool	isNewChannel = false;

	if (!channel)
	{
		channel = createChannel(channelName);
		isNewChannel = true;
	}

	if (channel->isMember(client))
	{
		return ;
	}

	//5. 채널모드 체zm TODO

	if (channel->isInviteOnly())
	{
		if (!channel->isInvited(client))
		{
			client->sendReply(473, channelName + " :Cannot join channel (+i)");
			return;
		}

		channel->removeInvite(client);
	}

	if (!channel->getkey().empty())
	{
		if (key.empty() || key != channel->getkey())
		{
			client->sendReply(475, channelName + " :Cannot join channel (+k)");
			return;
		}
	}

	if (channel->getUserLimit() > 0)
	{
		if (channel->getMemberCount() >= (size_t)channel->getUserLimit())
		{
			client->sendReply(471, channelName + " :Cannot join channel (+l)");
			return;
		}
	}


	channel->addMember(client);

	if (isNewChannel)
	{
		channel->addOperator(client);
	}

	std::string	joinMsg = client->getPrefix() + " JOIN :" + channelName;
	channel->broadcast(joinMsg);

	if (!channel->getTopic().empty())
	{
		client->sendReply(332, channelName + " :" + channel->getTopic());
	}
	else
	{
		client->sendReply(331, channelName + " :No topic is set");
	}

	std::string	memberList = channel->getMemberList();
	client->sendReply(353, "= " + channelName + " :" + memberList);
	client->sendReply(366, channelName + " :End of /NAMES list");

	std::cout << " Client " << client->getNickname() \
			  << " joined channel " << channelName << std::endl;
}

void	Server::cmdPART(Client* client, Message &msg)
{
	if (msg.getParamCount() < 1)
	{
		client->sendReply(461, "PART :Not enough parameters");
		return;
	}

	std::string	channelName = msg.getParam(0);
	std::string	reason = (msg.getParamCount() > 1) ? msg.getParam(1) : "";

	Channel* channel = getChannelByName(channelName);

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

	std::string	partMsg = client->getPrefix() + " PART " + channelName;
	if (!reason.empty())
	{
		partMsg += " :" + reason;
	}
	channel->broadcast(partMsg);

	channel->removeMember(client);

	std::cout << " Client " << client->getNickname() << " left channel " << channelName << std::endl;

	if (channel->getMemberCount() == 0)
	{
		removeChannel(channelName);
	}

}

void	Server::cmdTOPIC(Client* client, Message &msg)
{
	if (msg.getParamCount() < 1)
	{
		client->sendReply(461, "TOPIC :Not enough parameters");
		return;
	}

	std::string	channelName = msg.getParam(0);
	Channel	*channel = getChannelByName(channelName);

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

	if (msg.getParamCount() == 1)
	{
		std::string	topic = channel->getTopic();
		if (topic.empty())
		{
			client->sendReply(331, channelName + " :No topic is set");
		}
		else
		{
			client->sendReply(332, channelName + " :" + topic);
		}
		return;
	}

	std::string	newTopic = msg.getParam(1);

	if (channel->isTopicRestricted() && !channel->isOperator(client))
	{
		client->sendReply(482, channelName + " :You're not channel operator");
		return;
	}

	channel->setTopic(newTopic);
	std::string	topicMsg = client->getPrefix() + " TOPIC " + channelName + " :" + newTopic;
	channel->broadcast(topicMsg);

	std::cout << " [" << channelName << "] Topic changed by " << \
	client->getNickname() << ": " << newTopic << std::endl;

}
