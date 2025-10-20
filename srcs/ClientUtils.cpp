#include "../headers/Client.hpp"
#include "../headers/Server.hpp"
#include "../headers/Channel.hpp"
#include "../headers/Reply.hpp"

void Client::Register(std::string cmd, std::vector<std::string> args, Server& srv) {
	if ( cmd == "NICK") handleNick(args, srv);
	else if (cmd == "USER") handleUser( args);
	if (isAuth && !this->password.empty() && !getNick().empty()) regisFinalCheck(srv);
}

std::string toUpper(const std::string& str) {
    std::string result = str;
    for (size_t i = 0; i < result.size(); ++i)
        result[i] = std::toupper(result[i]);
    return result;
}

void commandParser(std::string &str, std::string &cmd, std::vector<std::string> &args) {
	cmd.clear();
	args.clear();

	std::stringstream ss(str);
	ss >> cmd;
	cmd = toUpper(cmd);

	std::string tmp;
	while (ss >> tmp) {
		if (!tmp.empty() && tmp[0] == ':' && cmd != "NICK") {
			std::string lastParam = (cmd != "TOPIC") ? tmp.substr(1) : tmp;
			std::string rest;
			if (std::getline(ss, rest)) {
				lastParam += rest;
			}
			args.push_back(lastParam);
			break;
		}
		args.push_back(tmp);
	}
}

bool Client::checkClient( const Server& srv) {
	if (this->NickName.empty()){
		sendMsg(ERR_NONICKNAMEGIVEN(((getNick().empty() ? "*" : getNick()))));
		return true;
	}
	if (!isValidNick(this->NickName)) {
		sendMsg(ERR_ERRONEUSNICKNAME((getNick().empty() ? "*" : getNick()), this->NickName));
		return true;
	}
	
	std::map<int, Client>::const_iterator it = srv.getClients().begin();
	for (; it != srv.getClients().end(); it++) {
		if (it->second.getFd() != this->getFd() && 
		    !it->second.getNick().empty() && 
		    it->second.getNick() == this->NickName) {
			sendMsg(ERR_NICKNAMEINUSE((getNick().empty() ? "*" : getNick()), this->NickName));
			return true;
		}
	}
	
	if (!getUser().empty()) {
		sendMsg(ERR_ALRADYREGISTERED((getNick().empty() ? "*" : getNick())));
		return true;
	}
	if (this->UserArgs.size() < 4) { 
		std::string nick = getNick().empty() ? "*" : getNick();
		sendMsg(ERR_NEEDMOREPARAMS(nick, "USER"));
		return true;
	}
	if (isValidUser( this->UserArgs)) return true;
	
	
	return false;
}

void Client::regisFinalCheck( Server& srv) {
	if (checkClient( srv )){
		return ;
	}
	if (this->password == srv.getPass()){
		isRegis = true;

		srv.getRegisteredClients()[getNick()] = *this;
		sendWlcmMsg();
		return ;
	}
	else {
		if (password.empty()) {
			sendMsg(ERR_PASSWDMISMATCH((getNick().empty() ? "*" : getNick())));
			if (getAuth() || getRegis()){
				setAuth(false);
				setRegis(false);
			}
			throw std::runtime_error("Error: Password is required.");
		}
		if (password.length() > 25) {
			sendMsg(ERR_PASSWDMISMATCH((getNick().empty() ? "*" : getNick())));
			if (getAuth() || getRegis()){
				setAuth(false);
				setRegis(false);
			}
			throw std::runtime_error("Error :Password too long");

		}
		for (size_t i = 0; i < password.length(); i++) {
			char c = password[i];
			if (c <= 32 || c >= 127) {
				sendMsg(ERR_PASSWDMISMATCH((getNick().empty() ? "*" : getNick())));
				if (getAuth() || getRegis()){
					setAuth(false);
					setRegis(false);
				}
				throw std::runtime_error("Error: Invalid characters in password");
			}
		}
		if (password != srv.getPass()) {
			sendMsg(ERR_PASSWDMISMATCH((getNick().empty() ? "*" : getNick())));
			if (getAuth() || getRegis()){
				setAuth(false);
				setRegis(false);
			}
			throw std::runtime_error("ERR_PASSWDMISMATCH");
		}
	}
}

void Client::quit( Server& srv, int fd, size_t i, const std::vector<std::string>& args) {
	(void)fd;
	(void)i;
	std::string quitReason = "Client exited";
	if (!args.empty()) {
		quitReason = "";
		for (size_t idx = 0; idx < args.size(); idx++) {
			if (idx > 0) quitReason += " ";
			quitReason += args[idx];
		}
		if (!quitReason.empty() && quitReason[0] == ':') {
			quitReason = quitReason.substr(1);
		}
	}

	std::string quitMsg = ":" + getNick() + "!" + getUser() + "@" + getHost() + " QUIT :" + quitReason + "\r\n";
	std::map<std::string, Channel>& channels = srv.getChannels();
	std::vector<std::string> channelsToRemove;
	
	for (std::map<std::string, Channel>::iterator it = channels.begin(); it != channels.end(); it++) {
		Channel& channel = it->second;
		if (channel.isMember(*this)) {
			std::vector<Client> members = channel.getMembers();
			for (size_t j = 0; j < members.size(); j++) {
				if (members[j].getFd() != this->getFd()) {
					members[j].sendMsg(quitMsg);
				}
			}
			channel.removeMemberSilent(*this);
			if (channel.channelEmpty()) {
				channelsToRemove.push_back(channel.getName());
			}
		}
	}

	for (size_t j = 0; j < channelsToRemove.size(); j++) {
		channels.erase(channelsToRemove[j]);
	}
}

bool Client::cmdProcesser( std::string & str, Server& srv , size_t i) {
	std::string cmd;
	std::vector<std::string> args;
	commandParser( str, cmd, args);
	// std::cout << cmd << std::endl;

	if ( cmd == "PASS") {
		Pass(args);
		if (isAuth && !getNick().empty() && getBoolPass()) regisFinalCheck(srv);
	}
	else if (!getRegis() && (cmd == "USER" || cmd == "NICK")) Register(cmd, args, srv);
	else if (cmd == "USER" && getRegis()) sendMsg(ERR_ALRADYREGISTERED((getNick().empty() ? "*" : getNick())));
	else if (cmd == "NICK") handleNick(args, srv);
	else if (cmd == "PRIVMSG") 	privateMsg(srv, args);
	else if (cmd == "JOIN")		Channel::Join(args, *this, srv);
	else if (cmd == "KICK")		Channel::Kick(args, *this, srv);
	else if (cmd == "INVITE")	Channel::Invite(args, *this, srv);
	else if (cmd == "TOPIC")	Channel::Topic(args, *this, srv);
	else if (cmd == "MODE")		Channel::Mode(args, *this, srv);
	else if (cmd == "QUIT") {
		quit(srv, this->fd, i, args);
		return false;
	}
	else if (cmd == "CAP") {}
	else if (cmd == "PING") {}
	else if (cmd == "WHO") {}
	else sendMsg("421 " + getNick() + " " + cmd + " :Unknown command\r\n");
	return true;
}

bool Client::buffProcesser(Server &srv, size_t i) {

	while ("irc") {
		size_t ps = this->ReceivedBuff.find("\\r\\n");
		size_t delim = 4;
		if (ps == std::string::npos) {
			ps = this->ReceivedBuff.find("\r\n");
			delim = 2;
		}
		if (ps == std::string::npos) {
			ps = this->ReceivedBuff.find("\n");
			delim = 1;
		}
		if (ps == std::string::npos)
			break;

		std::string cmd = this->ReceivedBuff.substr(0, ps);
		if (cmd.length() > 512) {
			sendMsg("ERROR :Line too long\r\n");
			this->ReceivedBuff.erase(0, ps + delim);
			continue;
		}
		this->ReceivedBuff.erase(0, ps + delim);
		if (cmd.empty())
			continue;

		try {
			if (!cmdProcesser(cmd, srv, i))
				return false;
		}
		catch (std::exception &e) {
			std::string err(e.what());
			if (err.find("ERR_PASSWDMISMATCH") != std::string::npos)
				return false;
		}
	}
	return true;
}
