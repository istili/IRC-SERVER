#include "./headers/Server.hpp"
#include "./headers/Client.hpp"
#include <csignal>

static volatile bool g_running = true;

void signalHandler(int sig) {
	(void)sig;
	g_running = false;
	std::cout << "\nShutting down Server...\n";
}

int main(int ac, char **av) {
	if (ac != 3) {
		std::cerr << RED << "Usage: " << av[0] << " <port> <password>" << std::endl;
		std::cerr << RED << "port: 1-65535 (recommended: 6667-6669)" << std::endl;
		std::cerr << RED << "password: 1-255 printable characters (no spaces)" << RESET << std::endl;
		return 1;
	}

	signal(SIGINT, signalHandler);
	signal(SIGTERM, signalHandler);
	signal(SIGQUIT, signalHandler);
	signal(SIGPIPE, SIG_IGN);

	int listenSock = -1;
	try {
		Server srv(av[1], av[2]);

		listenSock = socket(AF_INET, SOCK_STREAM, 0);
		if (listenSock == -1) {
			perror("socket");
			return 1;
		}

		if (initServerSocket( srv, listenSock) != 0) {
			close(listenSock);
			return 1;
		}

		ServerMainLoop( srv, listenSock , g_running);

		// Cleanup
		std::cout << "Closing all client connections...\n";
		std::map<int, Client>& clients = srv.getClients();
		for (std::map<int, Client>::iterator it = clients.begin(); it != clients.end(); ++it) {
			close(it->first);
		}
		clients.clear();
		
		close(listenSock);

		return 0;
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}
}
