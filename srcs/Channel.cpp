/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:50:04 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:50:05 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Channel.hpp"
# include <algorithm>

Channel::Channel(const std::string &name)
	: _name(name), _inviteOnly(false), _topicRestricted(true), _userLimit(0) {}

Channel::~Channel() {}

std::string	Channel::getName() const { return _name; }
std::string	Channel::getTopic() const { return _topic; }
std::vector<Client*>	Channel::getMembers() const { return _members; }
std::vector<Client*>	Channel::getOperators() const { return _operators; }
size_t	Channel::getMemberCount() const { return _members.size(); }

bool	Channel::isInviteOnly() const { return _inviteOnly; }
bool	Channel::isTopicRestricted() const { return _topicRestricted; }
std::string	Channel::getkey() const { return _key; }
int	Channel::getUserLimit() const { return _userLimit; }

void	Channel::setInviteOnly(bool value) { _inviteOnly = value; }
void	Channel::setTopicRestricted(bool value) { _topicRestricted = value; }
void	Channel::setKey(const std::string &key) { _key = key; }
void	Channel::setUserLimit(int limit) { _userLimit = limit; }



void	Channel::setTopic(const std::string &topic) { _topic = topic; }

void	Channel::addMember(Client* client)
{
	if (!isMember(client))
	{
		_members.push_back(client);
	}
}

void	Channel::removeMember(Client* client)
{
	for (std::vector<Client*>::iterator it = _members.begin(); \
		it != _members.end(); ++it)
	{
		if (*it == client)
		{
			_members.erase(it);
			break;
		}
	}

	for (std::vector<Client*>::iterator it = _operators.begin(); \
		it != _operators.end(); ++it)
	{
		if (*it == client)
		{
			_operators.erase(it);
			break;
		}
	}

}

bool	Channel::isMember(Client* client) const
{
	for (std::vector<Client*>::const_iterator it = _members.begin(); \
		it != _members.end(); ++it)
	{
		if (*it == client)
			return true;
	}
	return false;
}

void	Channel::addOperator(Client* client)
{
	if (!isOperator(client))
	{
		_operators.push_back(client);
	}
}

void	Channel::removeOperator(Client* client)
{
	for (std::vector<Client*>::iterator it = _operators.begin(); \
		it != _operators.end(); ++it)
	{
		if (*it == client)
		{
			_operators.erase(it);
			break;
		}
	}
}

bool	Channel::isOperator(Client* client) const
{
	for (std::vector<Client*>::const_iterator it = _operators.begin(); \
		it != _operators.end(); ++it)
	{
		if (*it == client)
			return true;
	}
	return false;
}

void	Channel::broadcast(const std::string &message, Client* exclude)
{
	for (std::vector<Client*>::iterator it = _members.begin(); \
		it != _members.end(); ++it)
	{
		if (*it != exclude)
		{
			(*it)->sendMessage(message);
		}
	}
}

std::string	Channel::getMemberList() const
{
	std::string	list;

	for (std::vector<Client*>::const_iterator it = _members.begin(); \
		it != _members.end(); ++it)
	{
		if (isOperator(*it))
		{
			list += "@";
		}
		list += (*it)->getNickname();
		list += " ";
	}

	if (!list.empty() && list[list.length() - 1] == ' ')
	{
		list = list.substr(0, list.length() - 1);
	}

	return list;

}

void	Channel::addInvite(Client* client)
{
	if (!isInvited(client))
	{
		_inviteList.push_back(client);
	}
}

void	Channel::removeInvite(Client* client)
{
	for (std::vector<Client*>::iterator it = _inviteList.begin();
		it != _inviteList.end(); ++it)
	{
		if (*it == client)
		{
			_inviteList.erase(it);
			break;
		}
	}
}

bool	Channel::isInvited(Client* client) const
{
	for (std::vector<Client*>::const_iterator it = _inviteList.begin(); \
		it != _inviteList.end(); ++it)
	{
		if (*it == client)
			return true;
	}
	return false;
}