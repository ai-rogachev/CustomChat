#pragma once

#include "Command.h"

namespace PublicChat
{
	class ResOtherLeaveRoom : public Command
	{
	public:
		ResOtherLeaveRoom(const std::string& name);
		~ResOtherLeaveRoom();

		void Execute() const;
		std::string ToJSON();

	private:
		static std::string m_type;
		std::string m_userName;
	};
}