#include <iostream>
#include "..\include\Client.h"

namespace PublicChat
{
	Client::Client(ClientType& client) : 
		m_srvClient(client)
	{
	}

	void Client::Send(const std::string& msg)
	{
		std::cout << "send message - " << msg << std::endl;
		m_srvClient->SendMessage(msg);
	}

	void Client::Close()
	{
	}

	void Client::Start(
		Sockets::ServerSocket::OnReceived onReceived,
		Sockets::ServerSocket::OnClosed onClosed)
	{
		m_srvClient->Start(onReceived, onClosed);
	}

	void Client::OnReceive(const std::string& msg)
	{
	}

	void Client::OnClose()
	{
	}

}
