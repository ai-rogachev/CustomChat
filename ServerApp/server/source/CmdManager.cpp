/*
*/

#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "CmdManager.h"
#include "Client.h"

#include "CmdLogin.h"
#include "CmdError.h"

namespace PublicChat
{
	CmdManager::CmdManager(ICmdReceiver* pReveiver) :
		m_pReceiver(pReveiver)
	{
	}

	CmdManager::~CmdManager()
	{
	}

	void InitCmdLogin(
		rapidjson::Document& doc,
		std::unique_ptr<CmdLogin>& cmd)
	{
		static const char* members[] = { "login" };
		std::string login = doc[members[0]].GetString();

		cmd->SetLogin(login);
	}

	std::unique_ptr<Command> CmdManager::CreateCommand(
		const std::shared_ptr<Client>& client,
		std::shared_ptr<std::string> request)
	{
		rapidjson::Document doc;
		doc.Parse(request->c_str());

		static const char* members[] = { "type" };
		std::string type = doc[members[0]].GetString();

		if (type.compare(CmdLogin::Type()) == 0)
		{
			auto command = std::make_unique<CmdLogin>(client);
			InitCmdLogin(doc, command);
			return command;
		}
		// создать команду
		return std::make_unique<CmdError>(client, "ERROR: can't parse command");
	}

	void CmdManager::ExecuteRequest(
		const std::shared_ptr<Client>& client,
		std::shared_ptr<std::string> request)
	{
		auto cmd = CreateCommand(client, request);
		cmd->Execute();
	}

}