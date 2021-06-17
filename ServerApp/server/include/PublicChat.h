#pragma once

#include <map>
#include <mutex>

#include "Client.h"
#include "CommandManager.h"
#include "IReqReceiver.h"
#include "ILogger.h"
#include "ThreadsafeList.h"

namespace PublicChat
{
	class PublicChat : public IReqReceiver
	{
		using client_type = std::shared_ptr<Client>;

	public:
		PublicChat();

		bool Login(const std::shared_ptr<Client>& client) override;

		void AcceptClient(ClientType&& client);
		
		Room* CreateRoom(const std::string& id) override;
		void RemoveRoom(const std::string& id) override;

		Room* GetRoom(const std::string& id) override;

		void SetLogger(Log::ILogger* logger);

	private:
		void OnReceiveRequest(
			const std::shared_ptr<Client>& client,
			const std::string& message
		);

		void OnClosed(
			const std::shared_ptr<Client>& client
		);

		// Inherited via IReqReceiver
		virtual void Logout(const std::shared_ptr<Client>& client) override;

	private:
		std::mutex m_mutex;

		std::map<std::string, std::unique_ptr<Room>> m_rooms;
		
		// подключенные клиенты
		ThreadsafeList<client_type> m_onlineClients;
		
		// авторизованные пользователи
		ThreadsafeList<client_type> m_authClients;

		std::unique_ptr<CommandManager> m_cmdManager;

		Log::ILogger* m_logger;
	};
}