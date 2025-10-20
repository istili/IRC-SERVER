#include "../headers/Server.hpp"
#include "../headers/Client.hpp"
#include <cstring>

// External reference to shutdown flag from main.cpp
extern volatile bool g_running;

void Client::appendToBuff(const char *buff, size_t len) {
	if (ReceivedBuff.length() + len > 5000) {
		throw std::runtime_error("bzaaaf as7aybi bzaaaf");
	}
	ReceivedBuff.append(buff, len);
}

int initServerSocket( Server& srv, int listenSock) {

	int op = 1;
	if (setsockopt(listenSock, SOL_SOCKET, SO_REUSEADDR, &op, sizeof(op)) == -1) {
		perror("setsockopt SO_REUSEADDR");
		return 1;
	}
	
	sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(srv.getPort());
	addr.sin_addr.s_addr = INADDR_ANY;

	if (bind(listenSock, (struct sockaddr*)&addr, sizeof(addr)) == -1){
		perror("bind");
		return 1;
	}
	if (listen(listenSock, 5) == -1){
		perror("listen");
		return 1;
	}

	std::cout << BOLD_MAGENTA << "listening...:\n" << RESET;

	pollfd listenFd;
	listenFd.fd = listenSock;
	listenFd.events = POLLIN;
	srv.addFd(listenFd);

	return 0;
}

void cleanupClient( Server& srv, int clientFd, size_t& i)
{
	if (srv.getClients().find(clientFd) == srv.getClients().end()) return;

	Client &clt = srv.getClient(clientFd);

	if(clt.getRegis() && !clt.getNick().empty())
		srv.getRegisteredClients().erase(clt.getNick());
	
	close(clientFd);
	srv.getFds().erase(srv.getFds().begin() + i);
	srv.getClients().erase(clientFd);
	i--;
}

void ServerMainLoop( Server &srv, int listenSock, int g_running ) {
	std::string cIp;
	
	while ( g_running ) {
		int pollCount = poll(&srv.getFds()[0], srv.getFds().size(), -1);
		if (pollCount < 0) {
			if (!g_running) break;
			perror("poll");
			break;
		}

		for (size_t i = 0; i < srv.getFds().size(); i++) {
			if (srv.getFds()[i].revents & (POLLHUP | POLLERR | POLLNVAL)) {
				int cFd = srv.getFds()[i].fd;
				if (cFd != listenSock) {
					Client& clt = srv.getClient(cFd);
					std::vector<std::string> emptyArgs;
					clt.quit(srv, cFd, i, emptyArgs);
					cleanupClient(srv, cFd, i);
					continue;
				}
			}
			
			if (srv.getFds()[i].revents & POLLIN) {
				if(srv.getFds()[i].fd == listenSock) {

					struct sockaddr_in cAddr;
					socklen_t addrLen = sizeof(cAddr);

					int cSock = accept(listenSock, (struct sockaddr*)&cAddr, &addrLen);
					cIp = inet_ntoa(cAddr.sin_addr);

					if ( cSock >= 0) {
						pollfd clientPollFd = {cSock, POLLIN, 0};
						srv.addFd(clientPollFd);
						srv.getClients().insert(std::make_pair(cSock, Client(cSock)));
					}
				}
				else {
                    char buff[1024];
                    memset(buff, 0, sizeof(buff));
                    int cFd = srv.getFds()[i].fd;
                    ssize_t rBytes = recv(cFd, buff, sizeof(buff), 0);
                    
                    if (rBytes <= 0) {
                        Client& client = srv.getClient(cFd);
                        if (rBytes < 0)
                            perror("recv");
                        else if (!client.getBuff().empty())
                            client.buffProcesser(srv, i);
						std::vector<std::string> emptyArgs;
						client.quit(srv, cFd, i, emptyArgs);
						cleanupClient(srv, cFd, i);
                        continue;
                    }
                    
                    Client& client = srv.getClient(cFd);
                    client.setHostName(cIp);
                    client.appendToBuff(buff, static_cast<size_t>(rBytes));
                    if (!client.buffProcesser(srv, i)) {
						std::vector<std::string> emptyArgs;
						client.quit(srv, cFd, i, emptyArgs);
						cleanupClient(srv, cFd, i);
					}
                }
			}
		}
	}
}
