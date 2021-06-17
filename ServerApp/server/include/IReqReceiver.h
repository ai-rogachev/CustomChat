/*
	Интерфейс получателя для 
	выполнения логики работы сервера
*/
#pragma once

#include "Client.h"
#include "Room.h"

namespace PublicChat
{
	class IReqReceiver
	{
	public:
		virtual bool Login(const std::shared_ptr<Client>& client) = 0;
		virtual void Logout(const std::shared_ptr<Client>& client) = 0;

		virtual Room* CreateRoom(const std::string& id) = 0;
		virtual void RemoveRoom(const std::string& id) = 0;

		virtual Room* GetRoom(const std::string& id) = 0;
	};
}