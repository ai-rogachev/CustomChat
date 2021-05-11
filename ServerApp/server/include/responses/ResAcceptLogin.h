/*
*/
#pragma once

#include "Command.h"

namespace PublicChat
{
	class ResAcceptLogin : public Command
	{
	public:
		ResAcceptLogin();
		~ResAcceptLogin();

		// Inherited via Command
		virtual void Execute() const override;
		
		virtual std::string ToJSON() override;

	private:
		static std::string m_type;
	};
}