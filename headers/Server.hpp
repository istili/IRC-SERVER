#ifndef SERVER_HPP
#define SERVER_HPP

#include <iostream>
#include <sys/socket.h>
#include "netinet/in.h"
#include <arpa/inet.h>
#include <unistd.h>
#include <poll.h>
#include <vector>
#include "map"
#include "../headers/Channel.hpp"
#include <stdio.h>
#include <algorithm>
class Client;
class Channel;

class Server
{
private:
	std::map<std::string, Channel> _Channels;
	std::map<std::string, Client> _RegisteredClients;
	std::map<int, Client> Clients;

	std::string password;
	int port;

	std::vector<pollfd> fds;

public: 
	Server(char* port, char* pass);
	~Server();
	Server( const Server& srv);
	Server& operator=( const Server& srv);

	const std::string&                getPass() const ;
	std::vector<pollfd>&              getFds();
	int                               getPort() const ;
	void                              addFd( pollfd fd );
	bool                              checkNick( const std::string &nick) const;
	bool                              isRegistered( const std::string &nick) const;
	bool                              checkChannel(const std::string&) const;
	std::map<std::string, Client>&    getRegisteredClients();
	std::map<int, Client>&            getClients();
	const std::map<int, Client>&      getClients() const;
	const Client&                     getClientConst( int fd ) const;
	Client&                           getClient( int fd );
	Client                            getClient(std::string&);
	Channel                           getChannel(std::string);
	std::map<std::string, Channel>&	  getChannels();
	void sendMsgSrvr(int fd, const std::string& message) const;

	bool kickUser(Client&, std::string&, Channel&);
	int getFdByNick(const std::string&);

};

int initServerSocket( Server&, int);
void ServerMainLoop( Server&, int, int );
void cleanupClient( Server& srv, int clientFd, size_t& i);
#define RESET   "\033[0m"

// Regular Foreground Colors
#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

// Bold/Bright Foreground Colors
#define BOLD_BLACK   "\033[1;30m"
#define BOLD_RED     "\033[1;31m"
#define BOLD_GREEN   "\033[1;32m"
#define BOLD_YELLOW  "\033[1;33m"
#define BOLD_BLUE    "\033[1;34m"
#define BOLD_MAGENTA "\033[1;35m"
#define BOLD_CYAN    "\033[1;36m"
#define BOLD_WHITE   "\033[1;37m"

// Background Colors
#define BG_BLACK   "\033[40m"
#define BG_RED     "\033[41m"
#define BG_GREEN   "\033[42m"
#define BG_YELLOW  "\033[43m"
#define BG_BLUE    "\033[44m"
#define BG_MAGENTA "\033[45m"
#define BG_CYAN    "\033[46m"
#define BG_WHITE   "\033[47m"

#endif