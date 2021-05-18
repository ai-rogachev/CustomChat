#pragma once

#include "Command.h"

namespace PublicChat
{
	class ResOtherJoinRoom : public Command
	{
	public:
		ResOtherJoinRoom(const std::string& userName);
		~ResOtherJoinRoom();

		void Execute() const;
		std::string ToJSON();

	private:
		static std::string m_type;
		std::string m_userName;
	};
}