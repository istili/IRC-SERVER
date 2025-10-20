#include "../headers/Channel.hpp"
#include "../headers/Client.hpp"
#include "../headers/Reply.hpp"
#include "../headers/Server.hpp"

Channel::Channel() {}

Channel::Channel(const std::string& name)
: _name(name), _key(""), _inviteOnly(false), _restrictTopic(true)\
,_userLimit(USER_LIMIT) , _topic(""), _topicSetter(""), _topicSetTime(0), _creationTime(time(NULL)) {}

Channel::~Channel() {}

Channel::Channel(const Channel& a) { *this = a; }

Channel &Channel::operator=(const Channel& a) {
    if (this != &a) {
        _name = a._name;
        _key = a._key;
        _inviteOnly = a._inviteOnly;
        _userLimit = a._userLimit;
        _topic = a._topic;
        _topicSetter = a._topicSetter;
        _topicSetTime = a._topicSetTime;
        _creationTime = a._creationTime;
        _restrictTopic = a._restrictTopic;
        _regulars = a._regulars;
        _operators = a._operators;
        _invited = a._invited;
    }
    return *this;
}

std::string Channel::getName() const { return _name; }

std::string Channel::getKey() const { return _key; }

bool Channel::InviteOnly() const { return _inviteOnly; }

bool Channel::RestrictTopic() const { return _restrictTopic; }

int Channel::getUserLimit() const { return _userLimit; }

bool Channel::isRegular(Client& regularUser) const
    { return std::find(_regulars.begin(), _regulars.end(), regularUser) != _regulars.end(); }

void Channel::addRegular(Client& regularUser)
    { if (!isRegular(regularUser)) _regulars.push_back(regularUser); }

void Channel::removeRegular(Client& user) {
    std::vector<Client>::iterator it = std::find(_regulars.begin(), _regulars.end(), user);
    if (it != _regulars.end()) _regulars.erase(it);
}

bool Channel::isOperator(Client& operatorUser) const
    { return std::find(_operators.begin(), _operators.end(), operatorUser) != _operators.end(); }

void Channel::addOperator(Client& operatorUser)
    { if (!isOperator(operatorUser)) _operators.push_back(operatorUser); }

void Channel::removeOperator(Client& user) {
    std::vector<Client>::iterator it = std::find(_operators.begin(), _operators.end(), user);
    if (it != _operators.end()) _operators.erase(it);
}

void Channel::setKey(const std::string& key) { _key=key; }

void Channel::setInviteOnly(bool boolen) { _inviteOnly=boolen; }

void Channel::setUserLimit(int limit) { _userLimit=limit; }

void Channel::setTopicRestrict(bool boolen) { _restrictTopic=boolen; }

std::vector<Client> Channel::getMembers() const {
    std::vector<Client> allMembers = _operators;
    for (size_t i=0;i<_regulars.size();i++){
        if (std::find(allMembers.begin(), allMembers.end(), _regulars[i]) == allMembers.end())
            allMembers.push_back(_regulars[i]);
    }
    return allMembers;
}

bool Channel::operator==(const Channel& a) const { return _name == a._name; }

std::string Channel::getTopic() const { return _topic;}

void Channel::setTopic(const std::string& newTopic) {
    _topic = (newTopic[0] == ':') ? newTopic.substr(1) : newTopic;
}

bool Channel::isMember(Client& client) const {
    std::vector<Client> all = this->getMembers();
    return (std::find(all.begin(), all.end(), client) != all.end());
}

std::string Channel::getTopicSetter() const { return _topicSetter; }

std::string Channel::getTopicSetTime() const { return toString(_topicSetTime); }

std::string Channel::getCreationTime() const { return toString(_creationTime); }

void Channel::setTopicSetter(const std::string& topicSetter) { _topicSetter=topicSetter; }

void Channel::setCreationTime(time_t creationTime) { _creationTime=creationTime; }

void Channel::topicSetTime(time_t newTime) { _topicSetTime=newTime; }

bool Channel::channelEmpty() { return _operators.empty() && _regulars.empty(); }
