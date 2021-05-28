#include <iostream>
#include "Client.h"

namespace PublicChat
{
	Client::Client(ClientType& client) : 
		m_srvClient(client),
		m_bAuthorization(false),
		m_name(""),
		m_curRoom("")
	{
	}

	void Client::Send(const std::string& msg)
	{
		if (!m_bAuthorization)
			return;

		std::cout << "send message - " << msg << std::endl;
		m_srvClient->SendResponse(msg);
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
		return m_name;
	}

	void Client::SetRoom(const std::string& id)
	{
		m_curRoom = id;
	}

	std::string Client::GetRoom()
	{
		return m_curRoom;
	}

	void Client::SetSessionKey(const std::string& key)
	{
		m_sessionKey = key;
	}

	std::string Client::GetSessionKey()
	{
		return m_sessionKey;
	}
}
