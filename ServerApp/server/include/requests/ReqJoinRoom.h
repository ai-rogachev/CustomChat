#pragma once

#include "CommandEx.h"

namespace PublicChat
{
	class CmdJoinRoom : public CommandEx
	{
	public:
		CmdJoinRoom(const std::shared_ptr<Client>& client, ICmdReceiver* receiver);
		~CmdJoinRoom();

		// Inherited via CommandEx
		virtual void Execute() const override;

		static std::string Type();
		void SetRoomId(const std::string& roomId);

	private:
		std::string m_roomId;
		std::shared_ptr<Client> m_client;

		static std::string m_type;

	};
}