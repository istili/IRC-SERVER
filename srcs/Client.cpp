#include "../headers/Client.hpp"
#include "../headers/Channel.hpp"
#include "../headers/Server.hpp"
#include <algorithm>

Client::Client(int fd) {
	this->fd = fd;
	isAuth = false;
	isRegis = false;
}

Client::Client() {
	fd = -1;
	isAuth = false;
	isRegis = false;
}

Client &Client::operator=(const Client &clt) {
	if (this != &clt) {
		fd = clt.fd;
		NickName = clt.NickName;
		UserName = clt.UserName;
		isAuth = clt.isAuth;
		isRegis = clt.isRegis;
		ReceivedBuff = clt.ReceivedBuff;
	}
	return *this;
}

Client::~Client() {}

Client::Client(const Client &clt) { *this = clt; }

int Client::getFd() const { return fd; }

std::string Client::getBuff() const { return ReceivedBuff; }

std::string Client::getNick() const { return NickName; }

std::string Client::getUser() const { return UserName; }

bool Client::getAuth() const { return isAuth; }

bool Client::getRegis() const { return isRegis; }
bool Client::getBoolPass() const { return boolPass; }

void Client::setNickName(const std::string &nickName) { NickName = nickName; }

void Client::setUserName(const std::string &userName) { UserName = userName; }
void Client::setBoolPass(bool val) { boolPass = val; }
void Client::setHostName(const std::string &hostName) { HostName = hostName; }

void Client::setRealName(const std::string &realName) { RealName = realName; }

void Client::setAuth(bool val) { isAuth = val; }

void Client::setRegis(bool val) { isRegis = val; }

std::string Client::getHost() const { return this->HostName; }

std::string Client::getRealName() const { return this->RealName; }

bool Client::operator==(const Client &a) const { return NickName == a.getNick(); }

void Client::leaveAllChannels(Server& srv) {
	std::map<std::string, Channel>& channels = srv.getChannels();
	std::map<std::string, Channel>::iterator it = channels.begin();
	
    for (; it != channels.end(); it++) {
		Channel& chan = it->second;
        if (chan.isMember(*this)) {
			bool flag = false;
			if (chan.isOperator(*this)) flag = true;
			std::string partMsg = ":" + this->getNick() + "!" + this->getUser() + "@" +
        						  this->getHost() + " PART " + chan.getName() + "\r\n";
			if (srv.kickUser(*this, partMsg, chan)) continue;
			if (flag == true) chan.addOperatorifEmpty();
		}
    }
}

void Client::sendMsg(const std::string& message) const {
    if (fd > 0) {
        if (send(fd, message.c_str(), message.length(), 0) < 0) {
            std::cerr << "Error sending message to client: " << NickName << std::endl;
        }
    }
}

size_t Client::getjoinedChannelsCount() const { return _joinedChannels.size(); }

void Client::addjoinedChannel(const std::string& channel) {
	if (std::find(_joinedChannels.begin(), _joinedChannels.end(), channel) != _joinedChannels.end()) return;
	if (getjoinedChannelsCount() < CLIENT_CHANNEL_LIMIT)
		_joinedChannels.push_back(channel);
}

void Client::removejoinedChannel(const std::string& channel) {
	std::vector<std::string>::iterator it = std::find(_joinedChannels.begin(), _joinedChannels.end(), channel);
	if (it != _joinedChannels.end()) {
		_joinedChannels.erase(it);
	}
}
