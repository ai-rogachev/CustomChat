#include "PublicChat.h"
#include "ResOtherLeaveRoom.h"

namespace PublicChat
{
	PublicChat::PublicChat()
	{
		m_cmdManager = std::make_unique<CommandManager>(this);
	}

	bool PublicChat::Login(const std::shared_ptr<Client>& client)
	{
		auto pred = [client](const std::shared_ptr<Client>& other) {
			return client->GetName().compare(other->GetName()) == 0;
		};
		if (m_authClients.contain(pred))
			return false;

		m_authClients.push_front(client);
		m_logger->LogEvent(Log::LET_TRACE, "Login client " + client->GetName());
		return true;
	}

	void PublicChat::AcceptClient(ClientType&& client)
	{
		auto newClient = std::make_shared<Client>(client);
		m_onlineClients.push_front(newClient);

		std::weak_ptr<Client> clientWeak(newClient);

		auto onReceived = [newClient, this](const std::string& request)
		{
			//auto client = clientWeak.lock();
			//if (!client)
			//	return;
			auto message = std::string(request);
			this->OnReceiveRequest(newClient, message);
		};

		auto OnClose = [clientWeak, this]()
		{
			auto client = clientWeak.lock();
			if (!client)
				return;

			auto pred = [client](const std::shared_ptr<Client>& other) {
				return client->GetName().compare(other->GetName()) == 0;
			};
			if (!m_onlineClients.contain(pred))
				return;

			this->OnClosed(client);
		};

		newClient->Start(onReceived, OnClose);
	}

	Room* PublicChat::CreateRoom(const std::string& id)
	{
		std::unique_lock<std::mutex> lock(m_mutex);

		auto room = std::make_unique<Room>(id);
		m_rooms.emplace(id, std::move(room));

		m_logger->LogEvent(Log::LET_TRACE, "Create room " + id);

		return m_rooms[id].get();
	}

	void PublicChat::RemoveRoom(const std::string& id)
	{
		std::unique_lock<std::mutex> lock(m_mutex);

		m_rooms.erase(id);
		m_logger->LogEvent(Log::LET_TRACE, "Remove room " + id);
	}

	Room* PublicChat::GetRoom(const std::string& id)
	{
		if (m_rooms.find(id) == m_rooms.end())
			return nullptr;
		if (m_rooms[id] == nullptr)
			return nullptr;

		return m_rooms[id].get();
	}

	void PublicChat::SetLogger(Log::ILogger* logger)
	{
		m_logger = logger;
	}

	void PublicChat::OnReceiveRequest(
		const std::shared_ptr<Client>& client,
		const std::string& request)
	{
		m_cmdManager->ExecuteRequest(client, request);
	}

	void PublicChat::OnClosed(const std::shared_ptr<Client>& client)
	{
		std::string roomId = client->GetRoom();
		auto room = GetRoom(roomId);

		if (room != nullptr) 
		{
			room->Leave(client);

			// удалить комнату если она пуста
			if (room->IsEmpty())
			{
				RemoveRoom(roomId);
			}
			else
			{
				// оповестить других о новом 
				// пользователе в комнате
				auto cmd = std::make_unique<ResOtherLeaveRoom>(client->GetName());
				auto response = cmd->ToJSON();

				room->Deliver(response);
			}
		}

		m_authClients.remove_if(
			[&client](const client_type& item) {
				return client.get() == item.get();
			}
		);

		m_onlineClients.remove_if(
			[&client](const client_type& item) {
				return client.get() == item.get();
			}
		);
		
		m_logger->LogEvent(Log::LET_TRACE, "Client closed " + client->GetName());
	}
	void PublicChat::Logout(const std::shared_ptr<Client>& client)
	{
		m_logger->LogEvent(Log::LET_TRACE, "User logout " + client->GetName());

		// получить id текущей комнаты 
		std::string roomId = client->GetRoom();

		// получить комнату в которой 
		// находится текущий пользователь
		auto room = GetRoom(roomId);

		// удалить пользователя из комнаты
		if (room != nullptr)
		{
			room->Leave(client);
			// удалить комнату если она пуста
			if (room->IsEmpty())
				RemoveRoom(roomId);
		}
		m_authClients.remove_if(
			[&client](const client_type& item) {
				return client.get() == item.get();
			}
		);

		client->Logout();
	}
}  