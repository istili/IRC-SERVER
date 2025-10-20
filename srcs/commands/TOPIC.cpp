#include "../../headers/Channel.hpp"
#include "../../headers/Reply.hpp"
#include "../../headers/Client.hpp"
#include "../../headers/Server.hpp"
#include <algorithm>
#include <iterator>
#include <sstream>

static bool updateTopic(std::vector<std::string>& params, Channel& channel, Client& client) {
    if (params[1] == ":") {
        channel.setTopic("");
        channel.setTopicSetter("");
        channel.topicSetTime(0);
    } else {
        channel.setTopic(params[1]);
        channel.setTopicSetter(client.getNick());
        channel.topicSetTime(time(NULL));
    }
    std::string topicMessage = ":" + client.getNick() + "!" + client.getUser() + \
        "@" + client.getHost() + " TOPIC " + params[0] + " :" + channel.getTopic() + "\r\n";
    channel.prodcustMessage(topicMessage);
    return true;
}

static void displayTopic(Channel::v& params, Client& client, Channel& channel) {
    if (!channel.getTopic().empty()) {
        client.sendMsg(RPL_TOPIC(client.getNick(), params[0], channel.getTopic()));
        client.sendMsg(RPL_TOPICWHOTIME(client.getNick(), params[0], \
        channel.getTopicSetter(), channel.getTopicSetTime()));
    }
    else { client.sendMsg(RPL_NOTOPIC(client.getNick(), params[0])); }
}

static bool validateTopic(Channel::v& params, Client& client) {
    if (params.empty()) {
        client.sendMsg(ERR_NEEDMOREPARAMS(client.getNick(), "TOPIC"));
        return false;
    } if (!Channel::isValidChannelName(params[0])) {
        client.sendMsg(ERR_NOSUCHCHANNEL(client.getNick(), params[0]));
        return false;
    } return true;
}

bool Channel::Topic(Channel::v& params, Client& client, Server& srv) {
    if (!srv.isRegistered(client.getNick())) {
        client.sendMsg(ERR_NOTREGISTERED(params[0]));
        return false;
    }
    if (!validateTopic(params, client)) return false;

    std::map<std::string, Channel>& channels = srv.getChannels();
    std::map<std::string, Channel>::iterator it = channels.find(params[0]);
    Channel& channel = it->second;

    if (it == channels.end() || !channel.isMember(client)) {
        client.sendMsg(ERR_NOSUCHCHANNEL(client.getNick(), params[0]));
        return false;
    }
    if (!channel.isMember(client)) {
        client.sendMsg(ERR_NOTONCHANNEL(client.getNick(), params[0]));
        return false;
    }
    if (params.size() == 1) {
        displayTopic(params, client, channel);
        return true;
    }
    if (!channel.RestrictTopic() || (channel.RestrictTopic() && channel.isOperator(client))) {
        if (updateTopic(params, channel, client)) return true;
        return false;
    } else {
        client.sendMsg(ERR_CHANOPRIVSNEEDED(client.getNick(), params[0]));
        return false;
    }
    return true;
}
