/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:48:37 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:48:38 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

# include <string>

enum ClientState {
	UNREGISTERED,
	REGISTERED
};

class Client
{
	private:
		int	_fd;
		std::string	_nickname;
		std::string	_username;
		std::string	_realname;
		std::string	_hostname;
		
		std::string	_recvBuffer;
		std::string	_sendBuffer;

		ClientState	_state;
		bool	_passwordVerified;
		bool	_hasNickname;
		bool	_hasUsername;

	public:
		Client(int fd);
		~Client();
	//
		int	getFd() const;
		std::string	getNickname() const;
		std::string	getUsername() const;
		std::string	getRealname() const;
		std::string	getHostname() const;
		std::string	getPrefix() const; //
		ClientState	getState() const;
		bool	isRegistered() const;
		bool	isPasswordVerified() const;
	//
		void	setNickname(const std::string& nick);
		void	setUsername(const std::string& user);
		void	setRealname(const std::string& real);
		void	setHostname(const std::string& host);
		void	setPasswordVerified(bool status);
	//
		void	appendRecvBuffer(const std::string& data);
		bool	hasCompleteMessage() const;
		std::string	extractMessage();

		void	appendSendBuffer(const std::string& data);
		std::string	getSendBuffer() const;
		void	clearSendBuffer(size_t len);
	//
		void	sendMessage(const std::string& message);
		void	sendReply(int code, const std::string& message);

		
		

};



#endif
