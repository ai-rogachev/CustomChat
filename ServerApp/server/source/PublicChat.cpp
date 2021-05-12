#include "PublicChat.h"

namespace PublicChat
{
	PublicChat::PublicChat()
	{
		m_cmdManager = std::make_unique<CommandManager>(this);
	}

	void PublicChat::Login(const std::shared_ptr<Client>& client)
	{
		std::lock_guard<std::mutex> lock(m_mutex);

		m_authClients.emplace_back(client);
	}

	void PublicChat::AcceptClient(ClientType&& client)
	{
		std::lock_guard<std::mutex> lock(m_mutex);

		auto newClient = std::make_shared<Client>(client);
		m_onlineClients.emplace_back(newClient);

		std::weak_ptr<Client> clientWeak(newClient);

		auto onReceived = [newClient, this](const std::string msg)
		{
			//auto client = clientWeak.lock();
			//if (!client)
			//	return;
			auto message = std::make_shared<std::string>(msg);
			this->OnReceiveRequest(newClient, message);
		};

		auto OnClose = [clientWeak, this]()
		{
			auto client = clientWeak.lock();
			if (!client)
				return;
			this->OnClosed(client);
		};

		newClient->Start(onReceived, OnClose);
	}

	Room* PublicChat::CreateRoom(const std::string& id)
	{
		std::lock_guard<std::mutex> lock(m_mutex);

		auto room = std::make_unique<Room>(id);
		m_rooms.emplace(id, std::move(room));

		return m_rooms[id].get();
	}

	void PublicChat::RemoveRoom(const std::string& id)
	{
		std::lock_guard<std::mutex> lock(m_mutex);

		m_rooms.erase(id);
	}

	Room* PublicChat::GetRoom(const std::string& id)
	{
		if (m_rooms.find(id) == m_rooms.end())
			return nullptr;

		return m_rooms[id].get();
	}

	void PublicChat::OnReceiveRequest(
		const std::shared_ptr<Client>& client,
		std::shared_ptr<std::string> request)
	{
		m_cmdManager->ExecuteRequest(client, request);
	}

	void PublicChat::OnClosed(const std::shared_ptr<Client>& client)
	{
		std::lock_guard<std::mutex> lock(m_mutex);

		m_onlineClients.remove_if(
			[&client](const client_type& item) {
				return client.get() == item.get();
			}
		);
		
		m_authClients.remove_if(
			[&client](const client_type& item) {
				return client.get() == item.get();
			}
		);
		
		std::string roomId = client->GetRoom();
		if (!roomId.empty())
			m_rooms[roomId]->Leave(client);
	}
	void PublicChat::Logout(const std::shared_ptr<Client>& client)
	{
		std::lock_guard<std::mutex> lock(m_mutex);

		// получить id текущей комнаты 
		std::string roomId = client->GetRoom();

		// получить конмнату в которой 
		// находится текущий пользователь
		auto room = GetRoom(roomId);

		// удалить пользователя из комнаты
		if (room != nullptr)
			room->Leave(client);

		m_authClients.remove_if(
			[&client](const client_type& item) {
				return client.get() == item.get();
			}
		);
	}
}  