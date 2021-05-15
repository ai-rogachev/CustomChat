#include <signal.h>
#include <iostream>
#include <thread>

#include "PublicChat.h"

namespace
{
	// Логика работы сервера
	PublicChat::PublicChat chat;

	// Номер TCP порта по которому будут подключаться клиенты
	uint16_t port = 8765;
	std::string ip;

	// Остановить сервер
	bool shutDown = false;

	void OnAcceptClient(PublicChat::ClientType&& client)
	{
		chat.AcceptClient(std::move(client));
	}

	void OnSigInt(int)
	{
		shutDown = true;
	}

	bool CheckArguments(int argc, char* argv[])
	{
		if (argc < 3)
		{
			std::cerr <<
				"Usage: public-chat-server <ip-address> <port>\n" <<
				"Example:\n" <<
				"    websocket-server-async 127.0.0.1 8765\n";
			return false;
		}
		ip = argv[1];
		port = static_cast<uint16_t>(std::atoi(argv[2]));

		return true;
	}

	int InterruptableMain(int argc, char* argv[])
	{
		if (!CheckArguments(argc, argv))
			return EXIT_FAILURE;

		Sockets::ServerSocket server;
		if (!server.Bing(ip, port))
			return EXIT_FAILURE;

		server.Listen(OnAcceptClient);
		std::cout << "Now listening for connections on port "
			<< port << std::endl;

		while (!shutDown) {
			std::this_thread::sleep_for(std::chrono::milliseconds(100));
		}
		std::cout << "Program exiting." << std::endl;

		return EXIT_SUCCESS;
	}
};

int main(int argc, char* argv[])
{
	// Для обработки прерывания по <Ctrl>+<C>
	const auto interruptHandler = signal(SIGINT, OnSigInt);
	const auto returnValue = InterruptableMain(argc, argv);
	(void)signal(SIGINT, interruptHandler);
	return returnValue;
}