#pragma once

#include <list>

#include "Client.h"

namespace PublicChat
{
	class Room
	{
	public:
		Room(const std::string& id);

		void Join(std::shared_ptr<Client> client);
		void Leave(std::shared_ptr<Client> client);
	
		/// <summary>
		/// Отправить всем участникам группы
		/// </summary>
		/// <param name="msg"></param>
		void Deliver(std::shared_ptr<std::string> msg);

		std::string GetId();

	private:
		std::list<std::shared_ptr<Client>> m_clients;
		std::string m_id;
	};
}