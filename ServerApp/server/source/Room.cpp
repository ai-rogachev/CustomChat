#include "Room.h"

namespace PublicChat
{
	Room::Room(const std::string& id) :
		m_id(id)
	{
	}

	void Room::Join(std::shared_ptr<Client> client)
	{
		std::unique_lock<std::mutex> lock(m_mutex);
		
		auto exClient = std::find_if(m_clients.begin(), m_clients.end(), 
			[&client](std::shared_ptr<Client>& clt) {
				return client->GetName() == clt->GetName();
			}
		);
		if (exClient != m_clients.end())
			return;

		m_clients.push_back(client);
		client->SetRoom(m_id);
	}

	void Room::Leave(std::shared_ptr<Client> client)
	{
		std::unique_lock<std::mutex> lock(m_mutex);

		if (m_clients.empty())
			return;
		
		m_clients.remove_if(
			[&client](const client_type& item) { 
				return client.get() == item.get(); 
			}
		);

		client->SetRoom(std::string());
	}

	std::list<std::string> Room::GetParticipants()
	{
		std::list<std::string> participants;
		for (auto& client : m_clients)
		{
			participants.push_back(client->GetName());
		}
		return participants;
	}

	bool Room::IsClientInRoom(const std::string& name)
	{
		return false;
	}

	bool Room::IsEmpty()
	{
		return m_clients.empty();
	}

	void Room::Deliver(const std::string& response)
	{
		std::unique_lock<std::mutex> lock(m_mutex);

		for (auto client : m_clients)
		{
			client->Send(response);
		}
	}
	std::string Room::GetId()
	{
		return m_id;
	}
}