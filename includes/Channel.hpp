/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/27 11:48:47 by djang             #+#    #+#             */
/*   Updated: 2025/12/27 11:48:48 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHANNEL_HPP
# define CHANNEL_HPP

# include "Client.hpp"
# include <string>
# include <vector>

class Channel
{
	private:
		std::string	_name;
		std::string	_topic;
		std::vector	<Client*>	_members;
		std::vector	<Client*>	_operators;
		std::vector <Client*>	_inviteList;

		bool	_inviteOnly;
		bool	_topicRestricted;
		std::string	_key;
		int	_userLimit;

	public:
		Channel(const std::string &name);
		~Channel();


		std::string	getName() const;
		std::string	getTopic() const;
		std::vector<Client*>	getMembers() const;
		std::vector<Client*>	getOperators() const;
		size_t	getMemberCount() const;

		bool	isInviteOnly() const;
		bool	isTopicRestricted() const;
		std::string	getkey() const;
		int	getUserLimit() const;

		void	setInviteOnly(bool value);
		void	setTopicRestricted(bool value);
		void	setKey(const std::string &key);
		void	setUserLimit(int limit);

		void	setTopic(const std::string &topic);

		void	addMember(Client* client);
		void	removeMember(Client* client);
		bool	isMember(Client* client) const;

		void	addOperator(Client* client);
		void	removeOperator(Client* client);
		bool	isOperator(Client* client) const;

		void	broadcast(const std::string &message, Client* exclude = NULL);

		std::string	getMemberList() const;

		void	addInvite(Client* client);
		void	removeInvite(Client* client);
		bool	isInvited(Client* client) const;


};



#endif
