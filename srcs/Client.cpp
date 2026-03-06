/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:49:50 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:49:51 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "../includes/Client.hpp"
# include <sstream>

Client::Client(int fd)
	: _fd(fd), _state(UNREGISTERED), _passwordVerified(false), _hasNickname(false), \
	_hasUsername(false) {}

Client::~Client() {}

int	Client::getFd() const { return _fd; }
std::string	Client::getNickname() const { return _nickname; }
std::string	Client::getUsername() const { return _username; }
std::string	Client::getRealname() const { return _realname; }
std::string	Client::getHostname() const { return _hostname; }
ClientState	Client::getState() const { return _state; }
bool	Client::isRegistered() const { return _state == REGISTERED; }
bool	Client::isPasswordVerified() const { return _passwordVerified; }

std::string	Client::getPrefix() const
{
	std::string prefix = ":" + _nickname;
	if (!_username.empty() && !_hostname.empty())
	{
		prefix += "!" + _username + "@" + _hostname;
	}
	return prefix;
}

void	Client::setNickname(const std::string& nick)
{
	_nickname = nick;
	_hasNickname = true;

	if (_hasNickname && _hasUsername)
	{
		_state = REGISTERED;
	}
}

void	Client::setUsername(const std::string& user)
{
	_username = user;
	_hasUsername = true;

	if (_hasNickname && _hasUsername)
	{
		_state = REGISTERED;
	}
}

void	Client::setRealname(const std::string& real) { _realname = real; }
void	Client::setHostname(const std::string& host) { _hostname = host; }
void	Client::setPasswordVerified(bool status) { _passwordVerified = status; }



void	Client::appendRecvBuffer(const std::string& data)
{
	_recvBuffer += data;
}

bool	Client::hasCompleteMessage() const
{
	return _recvBuffer.find("\r\n") != std::string::npos;
}

std::string	Client::extractMessage()
{
	size_t	pos = _recvBuffer.find("\r\n");
	if (pos == std::string::npos)
	{
		return "";
	}
	std::string	message = _recvBuffer.substr(0, pos);
	_recvBuffer = _recvBuffer.substr(pos + 2);
	return message;
}



void	Client::appendSendBuffer(const std::string& data)
{
	_sendBuffer += data;
}

std::string	Client::getSendBuffer() const
{
	return _sendBuffer;
}

void	Client::clearSendBuffer(size_t len)
{
	_sendBuffer = _sendBuffer.substr(len);
}


void	Client::sendMessage(const std::string& message)
{
	appendSendBuffer(message + "\r\n");
}

void	Client::sendReply(int code, const std::string &message)
{
	std::ostringstream	oss;
	oss << ":server ";
	if (code < 100) oss << "0";
	if (code < 10) oss << "0";
	oss << code << " " << _nickname << " " << message;
	sendMessage(oss.str());
}