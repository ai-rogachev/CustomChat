/*
	÷епочка дл€ перевода вход€щего сообщени€ в команду

	ƒобавить в JSON поле "тип команды" - название, чтобы пон€ть
	кой класс команды создавать
*/
#include <memory>
#include <string>

#include "rapidjson/document.h"

#include "Command.h"
#include "ICmdReceiver.h"

namespace PublicChat
{
	class Client;

	class CmdManager
	{
	public:
		CmdManager(ICmdReceiver* pReceiver);
		~CmdManager();

		std::unique_ptr<Command> CreateCommand(
			const std::shared_ptr<Client>& client,
			std::shared_ptr<std::string> request);

	private:
		ICmdReceiver* m_pReceiver;
	};
}