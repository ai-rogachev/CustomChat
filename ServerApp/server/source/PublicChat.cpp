#include "PublicChat.h"

namespace PublicChat
{
	const std::string roomName = "public";

	PublicChat::PublicChat()
	{
		m_cmdManager = std::make_unique<CmdManager>(this);
		CreateRoom(roomName);
	}

	void PublicChat::AcceptClient(ClientType&& client)
	{
		auto newClient = std::make_shared<Client>(client);
		m_onlineClients.emplace_back(newClient);

		std::weak_ptr<Client> clientWeak(newClient);

		auto onReceived = [newClient, this](const std::string msg)
		{
			//auto client = clientWeak.lock();
			//if (!client)
			//	return;
			auto message = std::make_shared<std::string>(msg);
			this->OnReceiveMessage(newClient, message);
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

	void PublicChat::CreateRoom(const std::string& id)
	{
		auto room = std::make_unique<Room>(id);
		m_rooms.emplace(id, std::move(room));
			//insert(std::make_pair(id, room));
	}

	void PublicChat::OnReceiveMessage(
		const std::shared_ptr<Client>& client,
		std::shared_ptr<std::string> message)
	{
		auto command = m_cmdManager->CreateCommand(client, message);
		command->Execute();
	}

	void PublicChat::OnClosed(const std::shared_ptr<Client>& client)
	{
		m_onlineClients.remove_if(
			[&client](const client_type& item) {
				return client.get() == item.get();
			}
		);

		return;

		m_rooms[roomName]->Leave(client);
	}
	void PublicChat::Login(std::shared_ptr<Client> client)
	{
	}
}  