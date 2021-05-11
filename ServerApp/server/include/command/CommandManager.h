/*
	÷епочка дл€ перевода вход€щего сообщени€ в команду

	ƒобавить в JSON поле "тип команды" - название, чтобы пон€ть
	кой класс команды создавать
*/
#pragma once

#include <memory>
#include <string>

#include "rapidjson/document.h"

#include "IReqReceiver.h"

namespace PublicChat
{
	class Client;
	class Command;
	
	class CommandManager
	{
	public:
		CommandManager(IReqReceiver* pReceiver);
		~CommandManager();

		void ExecuteRequest(
			const std::shared_ptr<Client>& client,
			std::shared_ptr<std::string> request);
	
	private:
		std::unique_ptr<Command> CreateCommand(
			const std::shared_ptr<Client>& client,
			std::shared_ptr<std::string> request);

		std::unique_ptr<Command> GetCommand(std::string type,
			const std::shared_ptr<Client>& client,
			rapidjson::Document& doc);

	private:
		IReqReceiver* m_pReceiver;
	};
}