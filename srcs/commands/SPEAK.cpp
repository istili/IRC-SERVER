#include "../../headers/Channel.hpp"
#include "../../headers/Client.hpp"
#include "../../headers/Server.hpp"
#include "../../headers/Reply.hpp"

std::string getParams(std::vector<std::string> params, size_t i) {
	std::vector<std::string>::iterator it = params.begin() + i;
	std::string outParam(it->substr((*it)[0]==':', it->size() - (*it)[0]==':'));
	for (it= params.begin() + i; it < params.end(); it++)
		outParam += " " + *it;
	return (outParam + "\n");
}

void Client::privateMsg(Server& srv, std::vector<std::string> args) {
	std::map<std::string, Client>& clients = srv.getRegisteredClients();
	std::map<std::string, Channel>& channels = srv.getChannels();

	if (args.size() < 2)
		sendMsg(ERR_NEEDMOREPARAMS(getNick(), "PRIVMSG"));
	std::stringstream ss(args[0]);
	std::string buff;
	std::string msg(args[1]);
	for (size_t i = 2; i != args.size(); i++) msg += " " + args[i];
	while (getline(ss, buff, ',')) {
		if (channels.find(buff) != channels.end())
		{
			if (!channels[buff].isMember(*this)) {
				sendMsg(ERR_CANNOTSENDTOCHAN(getNick(), buff));
				continue;
			}
			std::vector<Client> cls;
			cls = channels[buff].getMembers();
			for (std::vector<Client>:: iterator i=cls.begin(); i!=cls.end(); i++) {
				if (i->getNick() != getNick())
					i->sendMsg(":" + getNick() + " PRIVMSG " + buff + " " + msg + "\r\n");
			}
		}
		else if (buff[0] == '#' || buff[0] == '&')
			sendMsg(ERR_NOSUCHCHANNEL(getNick(), buff));
		else if(srv.checkNick(buff)) {
			Client& target = clients[buff];
			target.sendMsg(":" + getNick() + " PRIVMSG " + buff + " " + msg + "\r\n");
		}
		else {
			sendMsg(ERR_NOSUCHNICK(getNick(), buff));
		}
	}
}
