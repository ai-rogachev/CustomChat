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
		if (!m_bAuthorization)
			return;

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

	bool Client::IsAuthorized()
	{
		return m_bAuthorization;
	}

	void Client::Login(const std::string& name)
	{
		m_name = name;
		m_bAuthorization = true;
	}

	void Client::Logout()
	{
		m_name.clear();
		m_bAuthorization = false;
	}

	std::string Client::GetName()
	{
		return std::string();
	}

	void Client::SetRoom(const std::string& id)
	{
	}

	std::string Client::GetRoom()
	{
		return std::string();
	}

	void Client::OnReceive(const std::string& msg)
	{
	}

	void Client::OnClose()
	{
	}

}
