CPP = c++

CPPFLAGS = -Wall -Wextra -Werror -std=c++98

NAME = ircserv

SRS = main.cpp ./srcs/Server.cpp ./srcs/Client.cpp ./srcs/Channel.cpp ./srcs/commands/JOIN.cpp \
	./srcs/commands/MODE.cpp ./srcs/commands/TOPIC.cpp ./srcs/commands/SPEAK.cpp ./srcs/commands/KICK.cpp \
	./srcs/commands/INVITE.cpp ./srcs/ChannelUtils.cpp ./srcs/ClientUtils.cpp ./srcs/commands/authentication.cpp \
	./srcs/ServerUtils.cpp

HEADERS = ./headers/Server.hpp ./headers/Client.hpp ./headers/Channel.hpp ./headers/Reply.hpp

OBJ = $(SRS:.cpp=.o)

all : $(NAME)

$(NAME) : $(OBJ)
	$(CPP) $(CPPFLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp $(HEADERS)
	$(CPP) $(CPPFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all
