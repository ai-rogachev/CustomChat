/*
*/

#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "CommandManager.h"
#include "Client.h"

#include "CmdLogin.h"
#include "CmdLogout.h"
#include "CmdError.h"
#include "CmdCreateRoom.h"
#include "CmdJoinRoom.h"
#include "CmdLeaveRoom.h"
#include "CmdMessage.h"

namespace PublicChat
{
	CommandManager::CommandManager(ICmdReceiver* pReveiver) :
		m_pReceiver(pReveiver)
	{
	}

	CommandManager::~CommandManager()
	{
	}

	void InitCmdLogin(
		rapidjson::Document& doc,
		std::unique_ptr<CmdLogin>& cmd)
	{
		static const char* members[] = { "name" };
		std::string login = doc[members[0]].GetString();

		cmd->SetLogin(login);
	}

	void InitCmdJoinRoom(
		rapidjson::Document& doc,
		std::unique_ptr<CmdJoinRoom>& cmd)
	{
		// сохранение параметров команды
	}

	void InitCmdLeaveRoom(
		rapidjson::Document& doc,
		std::unique_ptr<CmdLeaveRoom>& cmd)
	{
		// сохранение параметров команды
	}

	void InitCmdMessage(
		rapidjson::Document& doc,
		std::unique_ptr<CmdMessage>& cmd)
	{
		// сохранение параметров команды
	}

	void CommandManager::ExecuteRequest(
		const std::shared_ptr<Client>& client,
		std::shared_ptr<std::string> request)
	{
		auto cmd = CreateCommand(client, request);
		cmd->Execute();
	}

	std::unique_ptr<Command> CommandManager::CreateCommand(
		const std::shared_ptr<Client>& client,
		std::shared_ptr<std::string> request)
	{
		rapidjson::Document doc;
		doc.Parse(request->c_str());

		static const char* members[] = { "type" };
		std::string type = doc[members[0]].GetString();
		
		return GetCommand(type, client, doc);
	}

	std::unique_ptr<Command> CommandManager::GetCommand(
		std::string type,
		const std::shared_ptr<Client>& client,
		rapidjson::Document& doc)
	{
		// 1 login
		if (type.compare(CmdLogin::Type()) == 0)
		{
			auto command = std::make_unique<CmdLogin>(client, m_pReceiver);
			InitCmdLogin(doc, command);
			return command;
		}
		// 2 logout
		if (type.compare(CmdLogout::Type()) == 0)
		{
			auto command = std::make_unique<CmdLogout>(client, m_pReceiver);
			return command;
		}
		// 3 join to room
		if (type.compare(CmdJoinRoom::Type()) == 0)
		{
			auto command = std::make_unique<CmdJoinRoom>(client, m_pReceiver);
			InitCmdJoinRoom(doc, command);
			return command;
		}
		// 5 leave room
		if (type.compare(CmdLeaveRoom::Type()) == 0)
		{
			auto command = std::make_unique<CmdLeaveRoom>(client, m_pReceiver);
			InitCmdLeaveRoom(doc, command);
			return command;
		}
		// 6 retranslate message
		if (type.compare(CmdMessage::Type()) == 0)
		{
			auto command = std::make_unique<CmdMessage>(client, m_pReceiver);
			InitCmdMessage(doc, command);
			return command;
		}
		// создать команду
		return std::make_unique<CmdError>(client, "ERROR: can't parse command");
	}

}