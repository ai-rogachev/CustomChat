/*
*/
#pragma once

#include "Command.h"

namespace PublicChat
{
	class CmdAcceptLogin : public Command
	{
	public:
		CmdAcceptLogin();
		~CmdAcceptLogin();

		// Inherited via Command
		virtual void Execute() const override;
		
		virtual std::string ToJSON() override;

	private:
		static std::string m_type;
	};
}