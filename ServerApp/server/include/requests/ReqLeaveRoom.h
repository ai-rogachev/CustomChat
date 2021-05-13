#pragma once

#include "CommandEx.h"

namespace PublicChat
{
	class ReqLeaveRoom : public CommandEx
	{
		using base = CommandEx;
	public:
		ReqLeaveRoom(const std::shared_ptr<Client>& client,
			IReqReceiver* receiver);
		~ReqLeaveRoom();

		// Inherited via CommandEx
		virtual void Execute() const override;
		static std::string Type();

	private:
		std::shared_ptr<Client> m_client;
		static std::string m_type;

	};

}