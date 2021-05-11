#include "Room.h"

namespace PublicChat
{
	Room::Room(const std::string& id)
	{
	}

	void Room::Join(std::shared_ptr<Client> client)
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		m_clients.push_back(client);
	}

	void Room::Leave(std::shared_ptr<Client> client)
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		if (m_clients.empty())
			return;
		
		m_clients.remove_if(
			[&client](const client_type& item) { 
				return client.get() == item.get(); 
			}
		);
	}

	std::list<std::string> Room::GetParticipants()
	{
		return std::list<std::string>();
	}

	bool Room::IsClientInRoom(const std::string& name)
	{
		return false;
	}

	void Room::Deliver(std::shared_ptr<std::string> msg)
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		for (auto client : m_clients)
		{
			client->Send(*msg);
		}
	}
	std::string Room::GetId()
	{
		return std::string();
	}
}