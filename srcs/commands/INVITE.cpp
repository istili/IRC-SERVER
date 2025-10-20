#include "../../headers/Channel.hpp"
#include "../../headers/Reply.hpp"
#include "../../headers/Client.hpp"
#include "../../headers/Server.hpp"

static bool authorizeInvite(Channel& chan, Client& client, InviteArgs o, Server& srv) {
    if (!chan.isMember(client)) {
        client.sendMsg(ERR_NOTONCHANNEL(client.getNick(), o.channelName));
        return false;
    }
    if (chan.InviteOnly() && !chan.isOperator(client)) {
        client.sendMsg(ERR_CHANOPRIVSNEEDED(client.getNick(), o.channelName));
        return false;
    }
    if (!srv.checkNick(o.nickName)) {
        client.sendMsg(ERR_NOSUCHNICK(client.getNick(), o.nickName));
        return false;
    }
    return true;
}

static bool coreInvite(Client& client, Server& srv, InviteArgs o) {
    std::map<std::string, Channel>& channels = srv.getChannels();
    std::map<std::string, Channel>::iterator pos = channels.find(o.channelName);
    if ((pos == channels.end())) {
        client.sendMsg(ERR_NOSUCHCHANNEL(client.getNick(), o.channelName));
        return false;
    }

    Channel& chan = pos->second;
    if (!authorizeInvite(chan, client, o, srv)) return false;

    std::map<std::string, Client>& clients = srv.getRegisteredClients();
    Client& target = clients[o.nickName];

    if (chan.isMember(target)) {
        client.sendMsg(ERR_USERONCHANNEL(client.getNick(), o.nickName, o.channelName));
        return false;
    }
    chan.addInvite(target);
    client.sendMsg(RPL_INVITING(client.getNick(), o.nickName, o.channelName));
    target.sendMsg(INVITE_MESSAGE(client.getNick(), o.channelName));
    return true;
}

bool Channel::Invite(std::vector<std::string>& params, Client& client, Server& srv) {
    if (!srv.isRegistered(client.getNick())) {
        client.sendMsg(ERR_NOTREGISTERED(params[1]));
        return false;
    }
    if (params.size() < 2) {
        client.sendMsg(ERR_NEEDMOREPARAMS(client.getNick(), "INVITE"));
        return false;
    }
    InviteArgs inviteArgs;
    inviteArgs.nickName = params[0];
    inviteArgs.channelName = params[1];
    if (!Channel::isValidChannelName(inviteArgs.channelName)) {
        client.sendMsg(ERR_NOSUCHCHANNEL(client.getNick(), inviteArgs.channelName));
        return false;
    }
    return coreInvite(client, srv, inviteArgs);
}
