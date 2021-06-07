#pragma once

#include "ServerSocket.h"

namespace PublicChat
{
	using ClientType = std::shared_ptr<Sockets::ServerSocket::Client>;

	class Client
	{
	public:
		Client(ClientType& client);
		
		void Send(const std::string& response, bool protect = true);
		void Close();
		
		virtual void Start(
			Sockets::ServerSocket::OnReceived onReceived,
			Sockets::ServerSocket::OnClosed onClosed);

		bool IsAuthorized();
		void Login(const std::string& name);
		void Logout();

		std::string GetName();

		void SetRoom(const std::string& id);
		std::string GetRoom();

		void SetSessionKey(const std::string& key);
		/// <summary>
		/// Сессионный ключ щифрования.
		/// </summary>
		/// <returns>Сессионный ключ.</returns>
		std::string GetSessionKey();

	private:
		ClientType m_srvClient;
		bool m_bAuthorization;
		std::string m_name;

		std::string m_curRoom;
		std::string m_sessionKey;
	};
}