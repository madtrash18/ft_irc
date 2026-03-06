/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:50:15 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:50:17 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Message.hpp"
# include <iostream>

Message::Message() {}

Message::~Message() {}

void	Message::parse(const std::string &raw)
{
	std::string	str = raw;

	if (!str.empty() && str[0] == ':')
	{
		size_t	pos = str.find(' ');
		if (pos != std::string::npos)
		{
			_prefix = str.substr(1, pos - 1);
			str = str.substr(pos + 1);
		}
	}

	size_t	pos = str.find(' ');
	if (pos == std::string::npos)
	{
		_command = str;
		return;
	}
	_command = str.substr(0, pos);
	str = str.substr(pos + 1);

	while (!str.empty())
	{
		if (str[0] == ':')
		{
			_params.push_back(str.substr(1));
			break;
		}

		pos = str.find(' ');
		if (pos == std::string::npos)
		{
			_params.push_back(str);
			break;
		}

		_params.push_back(str.substr(0, pos));
		str = str.substr(pos + 1);
	}
}

std::string	Message::getPrefix() const { return _prefix; }
std::string	Message::getCommand() const { return _command; }
std::vector<std::string>	Message::getParams() const { return _params; }
size_t	Message::getParamCount() const { return _params.size(); }

std::string	Message::getParam(size_t index) const
{
	if (index < _params.size())
	{
		return _params[index];
	}
	return "";
}

void	Message::print() const
{
	std::cout << "Prefix: [" << _prefix << "]" << std::endl;
	std::cout << "Command: [" << _command << "]" << std::endl;
	std::cout << "Params: ";
	for (size_t i = 0; i < _params.size(); i++)
	{
		std::cout << "[" << _params[i] << "] ";
	}
	std::cout << std::endl;
}