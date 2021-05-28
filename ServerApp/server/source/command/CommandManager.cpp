/*
*/

#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "ChainHandlerCrypto.h"
#include "CommandManager.h"
#include "Client.h"

#include "ReqLogin.h"
#include "ReqLogout.h"
#include "ReqCreateRoom.h"
#include "ReqJoinRoom.h"
#include "ReqLeaveRoom.h"
#include "ReqMessage.h"
#include "ResError.h"


namespace PublicChat
{
	CommandManager::CommandManager(IReqReceiver* pReveiver) :
		m_pReceiver(pReveiver)
	{
	}

	CommandManager::~CommandManager()
	{
	}

	void InitReqLogin(
		rapidjson::Document& doc,
		std::unique_ptr<ReqLogin>& cmd)
	{
		static const char* members[] = { "name", "client_public_key" };
		std::string login = doc[members[0]].GetString();
		std::string clientPublicKey = doc[members[1]].GetString();

		cmd->SetLogin(login);
		cmd->SetPublicKey(clientPublicKey);
	}

	void InitReqJoinRoom(
		rapidjson::Document& doc,
		std::unique_ptr<ReqJoinRoom>& cmd)
	{
		static const char* members[] = { "roomId" };
		std::string roomId = doc[members[0]].GetString();

		cmd->SetRoomId(roomId);
	}

	void InitReqMessage(
		rapidjson::Document& doc,
		std::unique_ptr<ReqMessage>& cmd)
	{
		rapidjson::StringBuffer buffer;
		rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
		doc.Accept(writer);

		std::string request = buffer.GetString();
		cmd->SetMessage(request);
	}

	void CommandManager::ExecuteRequest(
		const std::shared_ptr<Client>& client,
		std::shared_ptr<std::string> request)
	{
		// Преоборазовать входящий запрос
		std::unique_ptr<IChainHandler> handler =
			std::make_unique<ChainHandlerCrypto>(client);

		auto req = handler->Handle(request);

		// Выполнить входящий запрос
		auto cmd = CreateCommand(client, req);
		cmd->Execute();
	}

	std::unique_ptr<Command> CommandManager::CreateCommand(
		const std::shared_ptr<Client>& client,
		std::shared_ptr<std::string> request)
	{
		if (request->empty())
			return std::make_unique<ResError>(client, "ERROR: empty request.");;

		std::string type;
		rapidjson::Document doc;
		doc.Parse(request->c_str());

		if (!request->empty())
		{
			static const char* members[] = { "type" };
			type = doc[members[0]].GetString();
		}
		return GetCommand(type, client, doc);
	}

	std::unique_ptr<Command> CommandManager::GetCommand(
		std::string type,
		const std::shared_ptr<Client>& client,
		rapidjson::Document& doc)
	{
		// 1 login
		if (type.compare(ReqLogin::Type()) == 0)
		{
			auto command = std::make_unique<ReqLogin>(client, m_pReceiver);
			InitReqLogin(doc, command);
			return command;
		}
		// 2 logout
		if (type.compare(ReqLogout::Type()) == 0)
		{
			auto command = std::make_unique<ReqLogout>(client, m_pReceiver);
			return command;
		}
		// 3 join to room
		if (type.compare(ReqJoinRoom::Type()) == 0)
		{
			auto command = std::make_unique<ReqJoinRoom>(client, m_pReceiver);
			InitReqJoinRoom(doc, command);
			return command;
		}
		// 5 leave room
		if (type.compare(ReqLeaveRoom::Type()) == 0)
		{
			auto command = std::make_unique<ReqLeaveRoom>(client, m_pReceiver);
			return command;
		}
		// 6 retranslate message
		if (type.compare(ReqMessage::Type()) == 0)
		{
			auto command = std::make_unique<ReqMessage>(client, m_pReceiver);
			InitReqMessage(doc, command);
			return command;
		}
		// создать команду
		return std::make_unique<ResError>(client, "ERROR: can't parse command");
	}

}