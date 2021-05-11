#pragma once

#include "CommandEx.h"

namespace PublicChat
{
	class CmdLogout : public CommandEx
	{
		using base = CommandEx;
	public:
		CmdLogout(std::shared_ptr<Client> client,
			ICmdReceiver* receiver);
		~CmdLogout();

		// Inherited via CommandEx
		virtual void Execute() const override;
		
		static std::string Type();

	private:
		std::shared_ptr<Client> m_client;
		static std::string m_type;
	};

}