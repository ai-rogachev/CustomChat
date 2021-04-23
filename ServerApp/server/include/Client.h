#pragma once

#include "ServerSocket.h"

namespace PublicChat
{
	using ClientType = std::shared_ptr<Sockets::ServerSocket::Client>;

	class Client
	{
	public:
		Client(ClientType& client);
		
		void Send(const std::string& msg);
		void Close();
		
		virtual void Start(
			Sockets::ServerSocket::OnReceived onReceived,
			Sockets::ServerSocket::OnClosed onClosed);

	private:
		void OnReceive(const std::string& msg);
		void OnClose();


	private:
		ClientType m_srvClient;
	};

}