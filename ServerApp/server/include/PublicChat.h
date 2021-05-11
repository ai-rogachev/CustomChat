#pragma once

#include <map>
#include <mutex>

#include "Client.h"
#include "CommandManager.h"
#include "IReqReceiver.h"

namespace PublicChat
{
	class PublicChat : public IReqReceiver
	{
		using client_type = std::shared_ptr<Client>;

	public:
		PublicChat();

		void Login(const std::shared_ptr<Client>& client);

		void AcceptClient(ClientType&& client);
		
		Room* CreateRoom(const std::string& id) override;
		void RemoveRoom(const std::string& id) override;

		Room* GetRoom(const std::string& id) override;

	private:
		void OnReceiveRequest(
			const std::shared_ptr<Client>& client,
			std::shared_ptr<std::string> message
		);

		void OnClosed(
			const std::shared_ptr<Client>& client
		);

	private:
		std::mutex m_mutex;

		std::map<std::string, std::unique_ptr<Room>> m_rooms;
		
		// подключенные клиенты
		std::list<client_type> m_onlineClients;
		
		// авторизованные пользователи
		std::list<client_type> m_authClients;

		std::unique_ptr<CommandManager> m_cmdManager;

		// Inherited via IReqReceiver
		virtual void Logout(const std::shared_ptr<Client>& client) override;
	};
}