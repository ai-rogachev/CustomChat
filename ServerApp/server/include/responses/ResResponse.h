#pragma once

#include "Command.h"

namespace PublicChat
{
	class ResResponse : public Command
	{
	public:
		ResResponse(const std::string& type);
		~ResResponse();

		void Execute() const;
		std::string ToJSON();

	private:
		static std::string m_type;
		std::string m_resType;
	};
}