#pragma once

#include "CommandEx.h"

namespace PublicChat
{
	class CmdLeaveRoom : public CommandEx
	{
		using base = CommandEx;
	public:
		CmdLeaveRoom(std::shared_ptr<Client> client,
			ICmdReceiver* receiver);
		~CmdLeaveRoom();

		// Inherited via CommandEx
		virtual void Execute() const override;

		static std::string Type();
	};

}