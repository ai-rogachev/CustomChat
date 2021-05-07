/*
	÷епочка дл€ перевода вход€щего сообщени€ в команду

	ƒобавить в JSON поле "тип команды" - название, чтобы пон€ть
	кой класс команды создавать
*/
#pragma once

#include <memory>
#include <string>

#include "ICmdReceiver.h"

namespace PublicChat
{
	class Client;
	class Command;

	class CmdManager
	{
	public:
		CmdManager(ICmdReceiver* pReceiver);
		~CmdManager();

		void ExecuteRequest(
			const std::shared_ptr<Client>& client,
			std::shared_ptr<std::string> request);
	
	private:
		std::unique_ptr<Command> CreateCommand(
			const std::shared_ptr<Client>& client,
			std::shared_ptr<std::string> request);

	private:
		ICmdReceiver* m_pReceiver;
	};
}