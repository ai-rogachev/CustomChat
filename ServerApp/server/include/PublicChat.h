#pragma once

#include <map>

#include "Room.h"
#include "Client.h"

namespace PublicChat
{
	class PublicChat
	{
	public:
		PublicChat();

		void AcceptClient(ClientType&& client);
		void CreateRoom(const std::string& id);

	private:
		void OnReceiveMessage(
			const std::shared_ptr<Client>& client,
			std::shared_ptr<std::string> message
		);

		void OnClosed(
			const std::shared_ptr<Client>& client
		);

	private:
		std::map<std::string, std::unique_ptr<Room>> m_rooms;
	};
}