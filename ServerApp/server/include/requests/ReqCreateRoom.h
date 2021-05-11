#pragma once

#include "CommandEx.h"

namespace PublicChat
{
	class CmdCreateRoom : public CommandEx
	{
		using base = CommandEx;
	public:
		CmdCreateRoom(std::shared_ptr<Client> client,
			ICmdReceiver* receiver);
		~CmdCreateRoom();

		// Inherited via CommandEx
		virtual void Execute() const override;

		static std::string Type();
	};

}