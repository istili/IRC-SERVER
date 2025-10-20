#include "../headers/Channel.hpp"
#include "../headers/Client.hpp"
#include "../headers/Reply.hpp"
#include "../headers/Server.hpp"

void Channel::prodcustMessage(const std::string& message) {
    std::vector<Client> members = this->getMembers();
    std::vector<Client>::iterator iter = members.begin();
    for (;iter!=members.end();iter++)
        { iter->sendMsg(message); }
}

// void Channel::removeMember(Client& client) {
//     std::string name = client.getNick();
//     removeRegular(client);
//     removeOperator(client);

//     std::string partMsg = ":" + name + "!" + client.getUser() + "@" +
//         client.getHost() + " PART " + this->getName() + "\r\n";
//     client.sendMsg(partMsg);
//     prodcustMessage(partMsg);
// }

void Channel::removeMemberSilent(Client& client) {
    // Remove member without sending PART message (i used it for QUIT command)
    bool wasOperator = isOperator(client);
    removeRegular(client);
    removeOperator(client);
    if (wasOperator) {
        addOperatorifEmpty();
    }
}

bool Channel::isValidChannelName(const std::string& name) {
    if (name.empty() || name.size() > 50) { return false; }
    if (name[0] != '#' && name[0] != '&') { return false; }
    if (name.size() == 1) { return false; }
    for (size_t i=1; i < name.size(); i++) {
        char c = name[i];
        if (c == ' ' || c == ',' || c == ':' || c == 7)
            { return false; }
    }
    return true;
}

bool Channel::isUserOnChannel(const std::string& name, Server& srv) {
    std::map<std::string, Client> c =  srv.getRegisteredClients();
    std::map<std::string, Client>::iterator i = c.find(name);

    if (i != c.end() && isMember(i->second)) { return true; }
    return false;
}

std::string Channel::extractComment(std::vector<std::string>& args) {
    for (size_t i = 0; i < args.size(); i++) {
        std::cout << args[i] << std::endl;
    }
    return args[2];
}

std::vector<std::string> Channel::parsUsers(std::vector<std::string>& args) {
    std::vector<std::string> ret;
    if (args.size() < 2) { return ret; }
    std::stringstream ss(args[1]);
    std::string name;
    while (getline(ss, name, ','))
        { ret.push_back(name); }
    return ret;
}

Channel::v Channel::splitCommaSeparated(const std::string& s) {
    Channel::v tokens;
    std::stringstream ss(s);
    std::string token;
    while (getline(ss, token, ','))
        { tokens.push_back(token); }
    return tokens;
}


void Channel::removeInvite(const Client& client) {
    std::vector<std::string>::iterator it = std::find(_invited.begin(), _invited.end(), client.getNick());
    if (it != _invited.end())
        { _invited.erase(it); }
}

bool Channel::isInvited(const Client& client) const {
    return std::find(_invited.begin(), _invited.end(), client.getNick()) != _invited.end();
}

void Channel::addInvite(const Client& client) {
    if (!isInvited(client))
        { _invited.push_back(client.getNick()); }
}

size_t Channel::joinedChannelsCount() const {
    return getMembers().size();
}

void Channel::addOperatorifEmpty() {
    if (!_operators.size()) {
        if (!_regulars.empty()) {
            addOperator(_regulars[0]);
            std::cout << "NEW OPERATOR " << _operators[0].getNick() << std::endl;
            removeRegular(_regulars[0]);
        }
    }
}
