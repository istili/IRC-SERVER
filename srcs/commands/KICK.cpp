#include "../../headers/Channel.hpp"
#include "../../headers/Reply.hpp"
#include "../../headers/Client.hpp"
#include "../../headers/Server.hpp"
#include <set>

static bool userPrivileges(Channel& target, Client& client, const std::string& name) {
    if (!target.isMember(client)) {
        client.sendMsg(ERR_NOTONCHANNEL(client.getNick(), name));
        return false;
    } if (!target.isOperator(client)) {
        client.sendMsg(ERR_CHANOPRIVSNEEDED(client.getNick(), name));
        return false;
    } return true;
}

static void excuteKick(Server& srv, Client& client, Channel& target, KickArgs& kickArgs) {
    std::vector<std::string>::iterator j = kickArgs.users.begin();
    bool flag = false;

    for (;j != kickArgs.users.end(); j++) {
        if (!srv.checkNick(*j)) {
            client.sendMsg(ERR_NOSUCHNICK(client.getNick(), *j));
            continue;
        } else if (target.isUserOnChannel(*j, srv)) {
            Client kicked = srv.getClient(srv.getFdByNick(*j));
            if (!target.isUserOnChannel(kicked.getNick(), srv)) {
                client.sendMsg(ERR_USERNOTINCHANNEL(client.getNick(), *j, kickArgs.channelName));
                continue;
            }
            std::string kickMsg = KICK_MESSAGE(client.getNick(), kickArgs.channelName, kicked.getNick(), kickArgs.comment);
            if (target.isOperator(kicked)) flag = true;
            if (srv.kickUser(kicked, kickMsg, target)) return;
            if (flag) {
                flag = false;
                target.addOperatorifEmpty();
            }
        } else {
            client.sendMsg(ERR_USERNOTINCHANNEL(client.getNick(), *j, kickArgs.channelName));
            continue;
        }
    }
}

static void fillkickArgs(std::vector<std::string>& args, KickArgs& kickArgs)
{
    kickArgs.channelName = args[0];
    kickArgs.users = Channel::parsUsers(args);
    kickArgs.comment = (args.size() > 2) ? args[2] : "";
}

bool Channel::Kick(std::vector<std::string>& args, Client& client, Server& srv) {
    std::string channelName, comment;
    std::vector<std::string> users;
    KickArgs kickArgs;

    if (!srv.isRegistered(client.getNick())) {
        client.sendMsg(ERR_NOTREGISTERED(args[0]));
        return false;
    }
    if (args.size() < 2) {
        client.sendMsg(ERR_NEEDMOREPARAMS(client.getNick(), "KICK"));
        return false;
    }                                      
    
    fillkickArgs(args, kickArgs);

    if (!Channel::isValidChannelName(kickArgs.channelName)) {
        client.sendMsg(ERR_BADCHANMASK(client.getNick(), kickArgs.channelName));
        return false;
    }

    std::map<std::string, Channel>& channels = srv.getChannels();

    if (!kickArgs.channelName.empty() && !kickArgs.users.empty()) {
        if (channels.find(kickArgs.channelName) == channels.end()) {
            client.sendMsg(ERR_NOSUCHCHANNEL(client.getNick(), kickArgs.channelName));
            return false;
        }
        if (kickArgs.comment.empty())
            { kickArgs.comment = " :mcha dude mskin da7iya"; }

        Channel& target = channels[kickArgs.channelName];
        if (!userPrivileges(target, client, kickArgs.channelName))
            { return false; }

        excuteKick(srv, client, target, kickArgs);
        return true;
    }

    return false;
}
