#pragma once

#include <list>
#include <mutex>

#include "Client.h"

namespace PublicChat
{
	class Room
	{
		using client_type = std::shared_ptr<Client>;

	public:
		Room(const std::string& id);

		void Join(std::shared_ptr<Client> client);
		void Leave(std::shared_ptr<Client> client);
		std::list<std::string> GetParticipants();
		bool IsClientInRoom(const std::string& name);

		bool IsEmpty();

		/// <summary>
		/// Отправить всем участникам группы
		/// </summary>
		/// <param name="response"></param>
		void Deliver(const std::string& response);

		std::string GetId();

	private:
		std::list<std::shared_ptr<Client>> m_clients;
		std::string m_id;

		std::mutex m_mutex;
	};
}