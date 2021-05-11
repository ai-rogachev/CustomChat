#pragma once

#include "CommandEx.h"

namespace PublicChat
{
	class CmdMessage : public CommandEx
	{
		using base = CommandEx;
	public:
		CmdMessage(std::shared_ptr<Client> client,
			ICmdReceiver* receiver);
		~CmdMessage();

		// Inherited via CommandEx
		virtual void Execute() const override;

		static std::string Type();
	};

}