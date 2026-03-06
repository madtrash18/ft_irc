/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:48:58 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:48:59 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MESSAGE_HPP
# define MESSAGE_HPP

# include <string>
# include <vector>

class Message
{
	private:
		std::string	_prefix;
		std::string	_command;
		std::vector<std::string> _params;

	public:
		Message();
		~Message();

		void	parse(const std::string &raw);

		std::string	getPrefix() const;
		std::string	getCommand() const;
		std::vector<std::string>	getParams() const;
		std::string	getParam(size_t index) const;
		size_t	getParamCount() const;

		void	print() const;
};





#endif
