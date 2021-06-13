#include <signal.h>
#include <iostream>
#include <thread>

#include "PublicChat.h"
#include "LogConsole.h"

namespace
{
	void InitInterruptSignal();

	// Логика работы сервера
	PublicChat::PublicChat chat;
	std::unique_ptr<Log::ILogger> logger;

	// Номер TCP порта по которому будут подключаться клиенты
	uint16_t port = 8095;
	std::string ip;

	// Остановить сервер
	bool shutDown = false;

	void OnAcceptClient(PublicChat::ClientType&& client)
	{
		chat.AcceptClient(std::move(client));
	}

	void OnSigInt(int)
	{
		std::cout << "Are you sure want to stop the server? (Y/N) : ";
		std::string response;
		while (std::getline(std::cin, response))
		{
			if (response == "Y" || response == "y") {
				shutDown = true;
				break;
			}
			else if (response == "N" || response == "n") {
				InitInterruptSignal();
				break;
			}
			else {
				std::cout << "Type Y or N... : ";
			}
			std::cin.clear();
		}
	}

	void InitInterruptSignal() {
		// Для обработки прерывания по <Ctrl>+<C>
		const auto interruptHandler = signal(SIGINT, OnSigInt);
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

	void PrintHeader()
	{
		std::cout << "|------ MyMessenger Server ------|" << std::endl;
		std::cout << "|------        2021        ------|" << std::endl;
		std::cout << "" << std::endl;
		std::cout << "MyMessenger Server started at "
			<< "http://" << ip << ":" << port << std::endl;
		std::cout << "Press Ctrl + C for exit" << std::endl;

		std::cout << "" << std::endl;

		logger->LogEvent(Log::LET_INFO, "Server started.");
	}

	int InterruptableMain(int argc, char* argv[])
	{
		logger = std::make_unique<Log::LogConsole>();
		chat.SetLogger(logger.get());

		if (!CheckArguments(argc, argv))
			return EXIT_FAILURE;

		Sockets::ServerSocket server;
		if (!server.Bing(ip, port))
			return EXIT_FAILURE;

		server.Listen(OnAcceptClient);

		PrintHeader();
		while (!shutDown) {
			std::this_thread::yield();
		}

		server.Stop();
		logger->LogEvent(Log::LET_INFO, "Server stopted.");
		return EXIT_SUCCESS;
	}
};

int main(int argc, char* argv[])
{
	const auto interruptHandler = signal(SIGINT, OnSigInt);
	const auto returnValue = InterruptableMain(argc, argv);
	(void)signal(SIGINT, interruptHandler);
	return returnValue;
}