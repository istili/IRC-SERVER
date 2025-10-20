#pragma once

#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include "../headers/Client.hpp"
#define USER_LIMIT 20

class Channel
{
private:
    std::string _name;
    std::string _key;
    bool _inviteOnly;
    bool _restrictTopic;
    int _userLimit;
    std::string _topic;
    std::string _topicSetter;
    time_t _topicSetTime;
    time_t _creationTime;
    std::vector<std::string> _invited;

public:
    typedef std::vector<std::string> v;
    std::vector<Client> _operators;
    std::vector<Client> _regulars;
    Channel();
    ~Channel();
    Channel(const std::string&);
    Channel(const Channel&);
    Channel& operator=(const Channel&);
    bool operator==(const Channel&) const;

    std::string getName() const;
    std::string getKey() const;
    std::string getTopic() const;
    std::string getTopicSetter() const;
    std::string getCreationTime() const;
    std::string getModes() const;
    std::vector<Client> getMembers() const;
    std::string getTopicSetTime() const;
    int getUserLimit() const;
    bool RestrictTopic() const;
    bool InviteOnly() const;
    bool isRegular(Client&) const;
    bool isOperator(Client&) const;
    bool isMember(Client&) const;
    bool channelEmpty();
    bool isInvited(const Client&) const;

    void addRegular(Client&);
    void addOperator(Client&);
    void addInvite(const Client&);
    void removeMember(Client&);
    void removeMemberSilent(Client&);
    void removeRegular(Client&);
    void removeOperator(Client&);
    void removeInvite(const Client&);

    void setKey(const std::string&);
    void setInviteOnly(bool);
    void setTopicRestrict(bool);
    void setUserLimit(int);
    void setType(std::string&);
    void setTopic(const std::string&);
    void setTopicSetter(const std::string&);
    void setCreationTime(time_t creationTime);
    void topicSetTime(time_t);

    size_t joinedChannelsCount() const;
    static bool isValidChannelName(const std::string&);
    bool isUserOnChannel(const std::string& name, Server& srv);
    void joinOldChanOut(const std::string&, Client&);
    void joinNewChanOut(const std::string&, Client&);
    void prodcustMessage(const std::string&);
    void addOperatorifEmpty();
    static std::string extractComment(v&);
    static v parsUsers(v&);
    static v splitCommaSeparated(const std::string& s);
    template <typename T>
    std::string toString(const T& some) const {
        std::stringstream ss;
        ss << some;
        return ss.str();
    }

    // cmds
    static bool Join(v&, Client&, Server&);
	static void Mode(v, Client&, Server&);
    static bool Topic(v&, Client&, Server&);
    static bool Kick(v&, Client&, Server&);
    static bool Invite(v&, Client&, Server&);
};

struct KickArgs {
    std::string channelName;
    std::string comment;
    std::vector<std::string> users;
};

struct InviteArgs {
    std::string channelName;
    std::string nickName;
};

struct JoinArgs {
    std::vector<std::string> channelNames;
    std::vector<std::string> keys;
    std::string channelName;
    std::string key;
};
