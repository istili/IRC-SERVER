#include "../headers/Server.hpp"
#include "../headers/Client.hpp"
#include "../headers/Channel.hpp"
#include <stdlib.h>
#include <cerrno>
#include <climits>

static bool isValidPort(const std::string& portStr, int& portNum) {
    if (portStr.empty()) return false;
    for (size_t i = 0; i < portStr.length(); i++) {
        if (!std::isdigit(portStr[i])) return false;
    }
    char* endptr;
    errno = 0;
    long port = std::strtol(portStr.c_str(), &endptr, 10);
    if (errno == ERANGE || *endptr != '\0') return false;
    if (port < 1 || port > 65535) return false;
    
    portNum = static_cast<int>(port);
    return true;
}

static bool isValidPassword(const std::string& pass) {
    if (pass.empty()) return false;
    
    if (pass.length() > 255) return false;
    for (size_t i = 0; i < pass.length(); i++) {
        unsigned char c = pass[i];
        if (c < 33 || c > 126) return false;
    }
    
    return true;
}

Server::Server( char* port, char* pass) {
  std::string portStr(port);
  std::string passStr(pass);
  int portNum;
  if (!isValidPort(portStr, portNum)) {
      throw std::runtime_error("Error: Invalid port number. Port must be between 1 and 65535.");
  }
  if (!isValidPassword(passStr)) {
      throw std::runtime_error("Error: Invalid password. Password must be 1-255 printable ASCII characters (no spaces or control characters).");
  }
  this->password = passStr;
  this->port = portNum;
}

Server::~Server() {}

Server::Server( const Server& srv ) {
  if (this != &srv) {
    this->password = srv.password;
    this->port = srv.port;
    this->fds = srv.fds;
  }
}

Server& Server::operator=( const Server& srv ){
    if (this != &srv) {
    this->password = srv.password;
    this->port = srv.port;
    this->fds = srv.fds;
  }
  return *this;
}

const std::string& Server::getPass() const { return password; }

int Server::getPort() const { return port; }

std::vector<pollfd>& Server::getFds() { return fds; }

void Server::addFd( pollfd fd) {
  this->fds.push_back(fd);
}

Client& Server::getClient( int fd ){ return Clients.at(fd); }

const Client& Server::getClientConst( int fd ) const { return Clients.at(fd); }

std::map<int, Client>& Server::getClients() { return Clients; }

const std::map<int, Client>& Server::getClients() const { return Clients; }

std::map<std::string, Client>& Server::getRegisteredClients() { return _RegisteredClients; }

Client Server::getClient(std::string& clientName) {
  Client client;
  if (checkNick(clientName))
    client = _RegisteredClients[clientName];
  return client;
}

std::map<std::string, Channel>& Server::getChannels() { return _Channels; }

Channel Server::getChannel(std::string name) {
  Channel channel;
  if (checkChannel(name))
    channel = _Channels[name]; 
  return channel;
  
}

bool Server::checkNick( const std::string &nick) const  {
  std::map<int, Client>::const_iterator it = this->Clients.begin();
  std::map<int, Client>::const_iterator it2 = this->Clients.end();
  for (; it != it2; it++) {
    if (it->second.getNick() == nick) return true;
  }
  return false;
}

bool Server::isRegistered( const std::string &nick) const  {
  if (_RegisteredClients.find(nick) == _RegisteredClients.end())
    return (false);
  return (true);
}

bool  Server::checkChannel( const std::string &name) const {
    return (_Channels.find(name) != _Channels.end());
}

bool Server::kickUser(Client& client, std::string& kickMsg, Channel& target) {
    client.sendMsg(kickMsg);
    target.removeOperator(client);
    target.removeRegular(client);
    target.prodcustMessage(kickMsg);
    if (target.getMembers().empty() && _Channels.find(target.getName()) != _Channels.end()) {
      _Channels.erase(target.getName());
      return true;
    }
    return false;
}

void Server::sendMsgSrvr(int fd ,const std::string& message) const {
    if (fd > 0) {
        if (send(fd, message.c_str(), message.length(), 0) < 0) {
            std::cerr << "Error fd: " << fd << std::endl;
        }
    }
}

int Server::getFdByNick(const std::string& nick) {
  for (std::map<int, Client>::iterator it = Clients.begin(); it != Clients.end(); ++it) {
      if (it->second.getNick() == nick)
          return it->first;
  }
  return -1;
}
