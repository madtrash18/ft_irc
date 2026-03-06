# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/27 11:47:54 by djang             #+#    #+#              #
#    Updated: 2025/12/27 11:47:56 by djang            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = ircserv

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
CXXFLAGS = -std=c++98
INCLUDES = -I includes

SRCS = srcs/main.cpp \
       srcs/Server.cpp \
	   srcs/Client.cpp \
	   srcs/Channel.cpp \
	   srcs/Message.cpp \
	   srcs/cmd_auth.cpp \
	   srcs/cmd_channel.cpp \
	   srcs/cmd_message.cpp \
	   srcs/cmd_operator.cpp \
	   srcs/cmd_info.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
