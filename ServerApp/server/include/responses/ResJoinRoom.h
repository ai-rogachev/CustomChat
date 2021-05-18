#pragma once

#include "Command.h"
#include "Room.h"

namespace PublicChat
{
	class ResJoinRoom : public Command
	{
	public:
		ResJoinRoom(Room* room);
		~ResJoinRoom();

		void Execute() const;
		std::string ToJSON();

	private:
		static std::string m_type;
		Room* m_room;
	};
}