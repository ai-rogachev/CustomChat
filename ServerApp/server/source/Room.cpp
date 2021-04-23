#include "..\include\Room.h"

namespace PublicChat
{
	Room::Room(const std::string& id)
	{
	}

	void Room::Join(std::shared_ptr<Client> client)
	{
		m_clients.push_back(client);
	}

	void Room::Leave(std::shared_ptr<Client> client)
	{
		if (m_clients.empty())
			return;

		for (auto it = m_clients.begin(); it != m_clients.end(); it++)
		{
			if (it->get() == client.get())
				m_clients.erase(it);
		}
	}

	void Room::Deliver(std::shared_ptr<std::string> msg)
	{
		for (auto client : m_clients)
		{
			client->Send(*msg);
		}
	}
}