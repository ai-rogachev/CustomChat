#pragma once

#include "Command.h"

namespace PublicChat
{
	class ResResponse : public Command
	{
	public:
		ResResponse();
		~ResResponse();

		void Execute() const;
		std::string ToJSON();

	private:
		static std::string m_type;
	};
}