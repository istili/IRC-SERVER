#include "../../headers/Client.hpp"
#include "../../headers/Server.hpp"
#include "../../headers/Reply.hpp"


void Client::Pass(std::vector<std::string> args) {
	setBoolPass(false);
	if (args.empty()) {
		sendMsg(ERR_NEEDMOREPARAMS((getNick().empty() ? "*" : getNick()), "PASS"));
		return;
	}
	if (getRegis()) {
		sendMsg(ERR_ALRADYREGISTERED((getNick().empty() ? "*" : getNick())));
		return;
	}
	setBoolPass(true);
	const std::string& pass = args[0];
	this->password = pass;
}

void Client::sendWlcmMsg() const {
	sendMsg(":" IRC_SERVER_NAME " 001 " + getNick() + " :Welcome to the Internet Relay Network " + 
			getNick() + "!" + getUser() + "@" + getHost() + "\r\n");
	sendMsg(":" IRC_SERVER_NAME " 002 " + getNick() + " :Your host is " + IRC_SERVER_NAME + 
			", running version 1.0\r\n");
	sendMsg(":" IRC_SERVER_NAME " 003 " + getNick() + " :This Server was created today\r\n");
	sendMsg(":" IRC_SERVER_NAME " 004 " + getNick() + " " + IRC_SERVER_NAME + " 1.0 o nt\r\n");
}

// void Client::checkRegisCompletation( Server& srv) {
// 	if (getAuth() && !getNick().empty() && !getUser().empty()){
// 		if (!getRegis()) {
// 			this->setRegis(true);
// 			srv.getRegisteredClients()[getNick()] = *this;

// 			sendWlcmMsg();
// 			std::cout << BOLD_GREEN << "Client " << this->fd << " ( " << getNick()
// 				<< " ) fully registred!\n" << RESET;
// 		}
// 	}
// }

bool Client::isValidNick( const std::string& nick ) {
    if (nick.empty() || nick.length() > 9) return false;

    for (size_t j = 0; j < nick.length(); j++) {
        char c = nick[j];
        if (c == '\0' || c == '\r' || c == '\n' || c == ' ' ||
            c == '#' || c == '&' || c == '+' || c == '!') {
            return false;
        }
        if (!std::isalnum(c) && c != '[' && c != ']' && c != '{'
            && c != '}' && c != '\\' && c != '|' && c != '^' && c != '_' && c != '-') {
            return false;
        }
    }
    return true;
}

void Client::handleNick( std::vector< std::string>& args, Server& srv) {
	const std::string& newNick = args[0];
	if (args.empty()) {
		sendMsg(ERR_NONICKNAMEGIVEN((getNick().empty() ? "*" : getNick())));
		return;
	}
	if (args.size() > 1) {
		sendMsg(ERR_ERRONEUSNICKNAME((getNick().empty() ? "*" : getNick()), newNick));
		return;
	}
	if (getRegis()) {
		std::string oldNick = getNick();

		if (srv.getRegisteredClients().find(oldNick) != srv.getRegisteredClients().end())
			srv.getRegisteredClients().erase(oldNick);
		setNickName(newNick);
		srv.getRegisteredClients()[newNick] = *this;
		std::map<std::string, Channel>& channels = srv.getChannels();
		for (std::map<std::string, Channel>::iterator it = channels.begin(); it != channels.end(); it++) {
			Channel& channel = it->second;
			bool isOp = false;
			bool isReg = false;
			for (size_t i = 0; i < channel._operators.size(); i++) {
				if (channel._operators[i].getFd() == this->getFd()) {
					channel._operators[i].setNickName(newNick);
					isOp = true;
					break;
				}
			}
			for (size_t i = 0; i < channel._regulars.size(); i++) {
				if (channel._regulars[i].getFd() == this->getFd()) {
					channel._regulars[i].setNickName(newNick);
					isReg = true;
					break;
				}
			}
			if (isOp || isReg) {
				std::string nickMsg = ":" + oldNick + "!" + getUser() + "@" + getHost() + 
				                     " NICK :" + newNick + "\r\n";
				std::vector<Client> members = channel.getMembers();
				for (size_t i = 0; i < members.size(); i++) {
					if (members[i].getFd() != this->getFd())
						members[i].sendMsg(nickMsg);
				}
			}
		}
	}
	else setNickName(newNick);
}

static bool isValidUserName( const std::string& un) {
	if (un.empty() || un.length() > 50) return true;
	if (un[0] == '#' || un[0] == '&' || un[0] == ':' || un[0] == '-') return true;
	for (size_t i = 0; i < un.size(); i++) {
		char c = un[i];
		if (c <= 32 || c >= 127 || c == '@' || c == '!' || c == ':' || c == ' ') return true;
	}
	return false;
}


bool Client::isValidUser(std::vector< std::string >& args)
{
	if (args.size() < 4) {
		std::string nick = (getNick().empty() ? "*" : getNick());
		sendMsg(ERR_NEEDMOREPARAMS(nick, "USER"));
		return true;
	}
	std::string userName = args[0];
	if (userName.empty()) {
		std::string nick = (getNick().empty() ? "*" : getNick());
		sendMsg(ERR_NEEDMOREPARAMS(nick, "USER"));
		return true;
	}

	if (isValidUserName(userName)) {
		sendMsg(ERR_ERRONEUSNICKNAME((getNick().empty() ? "*" : getNick()), userName));
		return true;
	}

	std::string realName = args[3];

	if (realName.length() > 100) {
		std::string nick = (getNick().empty() ? "*" : getNick());
		sendMsg("Error: " + nick + " :Invalid realName (too long)\r\n");
		return true;
	}

	setUserName(userName);
	setRealName(realName);
	return false;
}

void Client::handleUser( std::vector< std::string >& args) {
	setAuth(true);
	UserArgs = args;
}
