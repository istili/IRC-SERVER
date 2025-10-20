#include "../../headers/Channel.hpp"
#include "../../headers/Client.hpp"
#include "../../headers/Server.hpp"
#include "../../headers/Reply.hpp"
#include <algorithm>
#include <sstream>
#include <map>
#include <vector>

std::string Channel::getModes() const {
	return (std::string("+n") + (RestrictTopic()?"t":"") + (InviteOnly()?"i":"") \
	+ (getUserLimit()==USER_LIMIT?"":"l") + (getKey().empty()?"":"k"));
}

void Channel::Mode(std::vector<std::string> args, Client& client, Server& srv) {
	std::map<std::string, Channel>& channels = srv.getChannels();

	if (!srv.isRegistered(client.getNick())) {
        client.sendMsg(ERR_NOTREGISTERED(args[0]));
        return;
    }
	if (args.empty()) {
		client.sendMsg(ERR_NOSUCHCHANNEL(client.getNick(), args[0]));
		return;
	} if (channels.find(args[0]) == channels.end()) {
		client.sendMsg(ERR_NOSUCHCHANNEL(client.getNick(), args[0]));
		return;
	} if (!Channel::isValidChannelName(args[0])) {
		client.sendMsg(ERR_NOSUCHCHANNEL(client.getNick(), args[0]));
		return;
	}

	Channel& target = channels.at(args[0]);
	std::string modes = target.getModes();

	if (args.size() < 2) {
		client.sendMsg(RPL_CHANNELMODEIS(client.getNick(), args[0], modes));
		client.sendMsg(RPL_CREATIONTIME(client.getNick(), args[0], target.getCreationTime()));
		return ;
	}
	if (!target.isMember(client)) {
		client.sendMsg(ERR_NOTONCHANNEL(client.getNick(), args[0]));
		return ;
	}
	if (!target.isOperator(client)) {
		client.sendMsg(ERR_CHANOPRIVSNEEDED(client.getNick(), args[0]));
		return ;
	}

	std::vector<std::string> params;
	std::stringstream s(args[2]);
	std::string buf;
	while (getline(s, buf, ','))
		params.push_back(buf);
	std::vector<std::string>::iterator param = params.begin();
	int op = -1;
	int num;
	for (size_t i = 0; i < args[1].size(); i++) {
		char c = args[1][i];
		op = (c == '-'?0:(c == '+'?1:op));
		if ((c == '-' || c == '+') && (args[1].find_first_of("-+", i + 1) == i + 1))
			return;
		switch (c) {
			case ('i'):
				target.setInviteOnly(op);
				break;
			case ('k'):
				if (!op)
					target.setKey("");
				else if (param == params.end()) {
					client.sendMsg(ERR_NEEDMOREPARAMS(client.getNick(), "MODE"));
					return ;
				}
				else 
					target.setKey(*(param++));
				break;
			case ('t'):
				target.setTopicRestrict(op);
				break;
			case ('l'): {
				if (!op)
					target.setUserLimit(USER_LIMIT);
				else if (param == params.end()){
					client.sendMsg(ERR_NEEDMOREPARAMS(client.getNick(), "MODE"));
					return ;
				}
				else if (std::stringstream(*(param++)) >> num)
					if (num < USER_LIMIT)
						target.setUserLimit(num);
					else
						target.setUserLimit(USER_LIMIT - 1);
				else
					throw std::runtime_error("stringstream conversion failled.");
				break;
			}
			case ('o'):
				if (param == params.end()) {
					client.sendMsg(ERR_NEEDMOREPARAMS(client.getNick(), "MODE"));
					return ;
				} 
				if (!srv.checkNick(*param)){
					client.sendMsg(ERR_NOSUCHNICK(client.getNick(), *param));
					return ;
				}
				if (op) {
					target.removeRegular(srv.getRegisteredClients()[*(param)]);
					target.addOperator(srv.getRegisteredClients()[*(param++)]);
				}
				else {
					target.removeOperator(srv.getRegisteredClients()[*(param)]);
					target.addRegular(srv.getRegisteredClients()[*(param++)]);
				}
				break;
			default:
				if (std::string("iktol+-").find(c) == std::string::npos) {
					client.sendMsg(ERR_UNKNOWNMDOE(client.getNick(), "" + c));
					return;
				}
		} 
		
	}
}
