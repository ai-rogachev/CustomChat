#pragma once

#include <map>

#include "Client.h"
#include "CmdManager.h"
#include "ICmdReceiver.h"
#include "Room.h"

namespace PublicChat
{
	class PublicChat : public ICmdReceiver
	{
		using client_type = std::shared_ptr<Client>;

	public:
		PublicChat();

		void AcceptClient(ClientType&& client);
		void CreateRoom(const std::string& id);

	private:
		void OnReceiveRequest(
			const std::shared_ptr<Client>& client,
			std::shared_ptr<std::string> message
		);

		void OnClosed(
			const std::shared_ptr<Client>& client
		);

	private:
		std::map<std::string, std::unique_ptr<Room>> m_rooms;
		std::list<client_type> m_onlineClients;

		std::unique_ptr<CmdManager> m_cmdManager;
	};
}