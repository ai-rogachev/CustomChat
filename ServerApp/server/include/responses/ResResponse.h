#pragma once

#include "Command.h"

namespace PublicChat
{
	class CmdResponse : public Command
	{
	public:
		CmdResponse();
		~CmdResponse();

		void Execute() const;
		std::string ToJSON();

	private:
		static std::string m_type;
	};
}