#include "../../headers/Channel.hpp"
#include "../../headers/Reply.hpp"
#include "../../headers/Client.hpp"
#include "../../headers/Server.hpp"
#include <algorithm>
#include <sstream>

void Channel::joinNewChanOut(const std::string& name, Client& client) {
    client.sendMsg(JOIN_MESSAGE(client.getNick(), client.getUser(), client.getHost(), name));
    client.sendMsg(MODE_MESSAGE(name, getModes()));
    client.sendMsg(RPL_NAMREPLY(client.getNick(), EqualSign, name, "@"+client.getNick()));
    client.sendMsg(RPL_ENDOFNAMES(client.getNick(), name));
}

void Channel::joinOldChanOut(const std::string& name, Client& client) {
    std::string joinMsg = JOIN_MESSAGE(client.getNick(), client.getUser(), client.getHost(), name);
    prodcustMessage(joinMsg);

    if (!getTopic().empty()) {
        client.sendMsg(RPL_TOPIC(client.getNick(), name, getTopic()));
        client.sendMsg(RPL_TOPICWHOTIME(client.getNick(), name,
            getTopicSetter(),getTopicSetTime()));
    } else { client.sendMsg(RPL_NOTOPIC(client.getNick(), name)); }
    
    std::ostringstream nameList;
    std::vector<Client> members = getMembers();
    for (size_t i=0;i<members.size();i++) {
        if (isOperator(members[i])) { nameList << "@"; }
        nameList << members[i].getNick();
        if (i < members.size() - 1) { nameList << " "; }
    }

    client.sendMsg(RPL_NAMREPLY(client.getNick(), EqualSign, name, nameList.str()));
    client.sendMsg(RPL_ENDOFNAMES(client.getNick(), name));
}

static void joinNewChannel(Server& srv, JoinArgs& joinArgs, Client& client) {
    Channel newChan(joinArgs.channelName);

    if (!joinArgs.key.empty())
        { newChan.setKey(joinArgs.key); }
    newChan.addOperator(client);

    std::map<std::string, Channel>& channels = srv.getChannels();
    channels[joinArgs.channelName] = newChan;

    Channel& channel = channels[joinArgs.channelName];
    channel.joinNewChanOut(joinArgs.channelName, client);
}

static void handleJoinRequest(JoinArgs& joinArgs, Client& client, Server& srv) {
    for (size_t i = 0; i < joinArgs.channelNames.size(); i++) {
        joinArgs.channelName = joinArgs.channelNames[i];
        joinArgs.key = (i < joinArgs.keys.size()) ? joinArgs.keys[i] : "";

        if (!Channel::isValidChannelName(joinArgs.channelName)) {
            client.sendMsg(ERR_NOSUCHCHANNEL(client.getNick(), joinArgs.channelName));
            continue;
        }
        std::map<std::string, Channel>::iterator it = srv.getChannels().find(joinArgs.channelName);
        if (it != srv.getChannels().end()) {
            Channel& existChan = it->second;
            if (!existChan.getKey().empty() && existChan.getKey() != joinArgs.key) {
                client.sendMsg(ERR_BADCHANNELKEY(client.getNick(), joinArgs.channelName));
                continue;
            } if (existChan.InviteOnly() && !existChan.isInvited(client)) {
                client.sendMsg(ERR_INVITEONLYCHAN(client.getNick(), joinArgs.channelName));
                continue;
            } if (existChan.getUserLimit() > 0 && \
                static_cast<size_t>(existChan.getUserLimit()) <= existChan.getMembers().size()) {
                client.sendMsg(ERR_CHANNELISFULL(client.getNick(), joinArgs.channelName));
                continue;
            } if (existChan.isMember(client)) { continue; }

            existChan.addRegular(client);
            existChan.removeInvite(client);
            existChan.joinOldChanOut(joinArgs.channelName, client);

        } else { joinNewChannel(srv, joinArgs, client); }
    }
}

bool Channel::Join(Channel::v& args, Client& client, Server& srv) {
    if (!srv.isRegistered(client.getNick())) {
        client.sendMsg(ERR_NOTREGISTERED(args[0]));
        return false;
    } if (args.empty()) {
        client.sendMsg(ERR_NEEDMOREPARAMS(client.getNick(), "JOIN"));
        return false;
    }

    const std::string channelNamesStr = args[0];
    const std::string keysStr = (args.size() > 1) ? args[1] : "";

    if (channelNamesStr == "0" && keysStr.empty()) {
        client.leaveAllChannels(srv);
        return true;
    }

    JoinArgs joinArgs;
    joinArgs.channelNames = Channel::splitCommaSeparated(channelNamesStr);
    joinArgs.keys = Channel::splitCommaSeparated(keysStr);

    if (!joinArgs.keys.empty() && joinArgs.keys.size() > joinArgs.channelNames.size()) {
        client.sendMsg(ERR_NEEDMOREPARAMS(client.getNick(), "JOIN"));
        return false;
    } if (client.getjoinedChannelsCount() >= CLIENT_CHANNEL_LIMIT) {
        client.sendMsg(ERR_TOOMANYCHANNELS(client.getNick(), joinArgs.channelNames[0]));
        return false;
    }

    return (handleJoinRequest(joinArgs, client, srv), true);
}
