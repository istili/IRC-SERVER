#pragma once

#include <iostream>
#include <exception>
#include <sstream>
#include <sys/socket.h>
#include <vector>
#include <algorithm>
#include <sstream>
#include <map>
#define CLIENT_CHANNEL_LIMIT 10

class Server;
class Channel;

class Client
{
private:
	int         	fd;
	std::string 	ReceivedBuff;
	std::string 	NickName;
	std::string 	UserName;
	std::string 	HostName;
    std::string 	RealName;
	bool        	isAuth;
	bool        	isRegis;
	std::string 	host;
	std::string 	password;
	bool 			boolPass;
	std::vector< std::string > UserArgs;
	std::vector<std::string> _joinedChannels;

public:
	Client();
	Client( int fd );
	Client( const Client& clt);
	Client& operator=( const Client& clt);
	bool operator==(const Client&) const;
	~Client();

	int         getFd() const;
	std::string getBuff() const;
	std::string getNick() const;
	std::string getUser() const;
	bool        getAuth() const;
	bool        getRegis() const;
	bool 		getBoolPass() const;
	std::string getHost() const;
	std::string getRealName() const;


	void        setNickName( const std::string& nickName );
	void        setUserName( const std::string& userName);
	void        setHostName( const std::string& hostName);
	void        setRealName( const std::string& realName);
	void        setAuth( bool val );
	void 		setBoolPass( bool val );
	void        setRegis( bool val );

	void        appendToBuff(const char* buff, size_t len);
	bool        buffProcesser( Server& srv, size_t i);
	bool        cmdProcesser( std::string & str, Server& srv , size_t i);

	size_t getjoinedChannelsCount() const;
	void addjoinedChannel(const std::string&);
	void removejoinedChannel(const std::string&);

	void leaveAllChannels(Server&);
	void sendMsg(const std::string& message) const;
	void privateMsg(Server& srv, std::vector<std::string> args);
	void Pass(std::vector<std::string>);
	void Register(std::string cmd, std::vector<std::string>, Server&);
	void Authenticate(std::string cmd, std::vector<std::string>, Server&);
	void checkRegisCompletation( Server& srv);
	void sendWlcmMsg() const;
	void handleNick( std::vector< std::string>& args, Server& srv);
	void 	handleUser( std::vector< std::string >& args);
	bool isValidUser( std::vector< std::string >& args );
	void regisFinalCheck( Server& srv);
	bool checkClient( const Server& srv);
	bool isValidNick( const std::string& nick );
	void quit( Server& srv, int fd, size_t i, const std::vector<std::string>& args = std::vector<std::string>());
};
