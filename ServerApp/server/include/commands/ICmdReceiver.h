/*
	Интерфейс получателя для 
	выполнения логики работы сервера
*/
#pragma once

#include "Client.h"

namespace PublicChat
{
	class ICmdReceiver
	{
	public:
		virtual void Login(std::shared_ptr<Client> client) = 0;
	};
}