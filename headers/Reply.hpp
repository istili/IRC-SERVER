#pragma once

#include <string>

#define IRC_SERVER_NAME "irc.1337.com"

#define JOIN_MESSAGE(nick, user, host, channel) \
    std::string(":" + nick + "!" + user + "@" + host + " JOIN " + channel + "\r\n")

#define MODE_MESSAGE(channel, modes) \
    std::string(":" IRC_SERVER_NAME " MODE " + channel + " " + modes + "\r\n")

#define KICK_MESSAGE(kicker, channel, target, reason) \
	std::string(":" + kicker + "!~" + kicker + " KICK " + channel + " " + target + " " + reason + "\r\n")

#define INVITE_MESSAGE(client, channel) \
	std::string(":" + client + " INVITES YOU TO " + channel + "\r\n")

#define RPL_TOPIC(nick, channel, topic) \
    std::string(":" IRC_SERVER_NAME " 332 " + nick + " " + channel + " :" + topic + "\r\n")

#define RPL_NOTOPIC(nick, channel) \
    std::string(":" IRC_SERVER_NAME " 331 " + nick + " " + channel + " :No topic is set" + "\r\n")

#define RPL_TOPICWHOTIME(nick, channel, setter, timestamp) \
    std::string(":" IRC_SERVER_NAME " 333 " + nick + " " + channel + " " + setter + " " + timestamp + "\r\n") // not sure

#define RPL_NAMREPLY(nick, type, channel, names) \
    std::string(":" IRC_SERVER_NAME " 353 " + nick + " " + type + " " + channel + " :" + names + "\r\n")

#define RPL_ENDOFNAMES(nick, channel) \
    std::string(":" IRC_SERVER_NAME " 366 " + nick + " " + channel + " :End of /NAMES list.\r\n")

#define RPL_CHANNELMODEIS(nick, channel, modes) \
	std::string(":" IRC_SERVER_NAME " 324 " + nick + " " + channel + " " + modes + "\r\n")

#define RPL_CREATIONTIME(nick, channel, time) \
	std::string(":" IRC_SERVER_NAME " 329 " + nick + " " + channel + " " + time + "\r\n")

#define RPL_INVITING(client, nick, channel) \
	std::string(":" IRC_SERVER_NAME " 341 " + client + " " + nick + " " + channel + "\r\n")

// Error messages
#define ERR_PASSWDMISMATCH(cmd) \
    std::string(":" IRC_SERVER_NAME " 464 " + cmd + " :Password incorrect\r\n")

#define ERR_ERRONEUSNICKNAME(nick, wrongnick) \
    std::string(":" IRC_SERVER_NAME " 432 " + nick + " " + wrongnick + " :Erroneus nickname\r\n")

#define ERR_NONICKNAMEGIVEN(nick) \
    std::string(":" IRC_SERVER_NAME " 431 " + nick + " :No nickname given\r\n")

#define ERR_NICKNAMEINUSE(nick, usednick) \
    std::string(":" IRC_SERVER_NAME " 433 " + nick + " " + usednick + " :Nickname is already in use\r\n")

#define ERR_ALRADYREGISTERED(nick) \
    std::string(":" IRC_SERVER_NAME " 462 " + nick + " :You may not reregister\r\n")

#define ERR_NOSUCHCHANNEL(nick, channel) \
    std::string(":" IRC_SERVER_NAME " 403 " + nick + " " + channel + " :No such channel\r\n")

#define ERR_NOSUCHNICK(nick, unkownNick) \
    std::string(":" IRC_SERVER_NAME " 401 " + nick + " " + unkownNick + " :No such nick/channel\r\n")

#define ERR_BADCHANNELKEY(nick, channel) \
    std::string(":" IRC_SERVER_NAME " 475 " + nick + " " + channel + " :Cannot join channel (+k) - wrong key\r\n")

#define ERR_INVITEONLYCHAN(nick, channel) \
    std::string(":" IRC_SERVER_NAME " 473 " + nick + " " + channel + " :Cannot join channel (+i) - you must be invited\r\n")

#define ERR_CHANNELISFULL(nick, channel) \
    std::string(":" IRC_SERVER_NAME " 471 " + nick + " " + channel + " :Cannot join channel (+l) - channel is full\r\n")

#define ERR_NEEDMOREPARAMS(nick, command) \
    std::string(":" IRC_SERVER_NAME " 461 " + nick + " " + command + " :Not enough parameters\r\n")

#define ERR_UNKNOWNERROR(nick, command, info) \
    std::string(":" IRC_SERVER_NAME " 400 " + nick + " " + command + " :" + info + "\r\n")

#define ERR_TOOMANYCHANNELS(nick, channel) \
        std::string(":" IRC_SERVER_NAME " 405 " + nick + " " + channel + " :You have joined too many channels\r\n")

#define ERR_CHANOPRIVSNEEDED(nick, channel) \
    std::string(":" IRC_SERVER_NAME " 482 " + nick + " " + channel + " :You're not channel operator\r\n")

#define ERR_NOTONCHANNEL(nick, channel) \
    std::string(":" IRC_SERVER_NAME " 442 " + nick + " " + channel + " :You're not on that channel\r\n")

#define ERR_CANNOTSENDTOCHAN(nick, channel) \
    std::string(":" IRC_SERVER_NAME " 404 " + nick + " " + channel + " :Cannot send to channel\r\n")

#define ERR_UNKNOWNMDOE(nick, modechar) \
    std::string(":" IRC_SERVER_NAME " 472 " + nick + " " + modechar + " :is unknown mode char to me\r\n")

#define ERR_USERNOTINCHANNEL(client, nick, channel) \
    std::string(":" IRC_SERVER_NAME " 441 " + client + " " + nick + " " + channel + " :They aren't on that channel\r\n")

#define ERR_BADCHANMASK(nick, channel) \
    std::string(":" IRC_SERVER_NAME " 476 " + nick + " " + channel + " :Bad Channel Mask\r\n")

#define ERR_USERONCHANNEL(client, nick, channel) \
    std::string(":" IRC_SERVER_NAME " 443 "+ client + " " + nick + " " + channel + " :is already on channel\r\n")

#define ERR_NOTREGISTERED(cmd) \
    std::string(":" IRC_SERVER_NAME " 451 <" + cmd + "> :You have not registered\r\n")

#define ERR_ERR_UNKNOWNCOMMAND(cmd) \
    std::string(":" IRC_SERVER_NAME " 421 " + cmd + " :Unknown command\r\n")

#define EqualSign "="