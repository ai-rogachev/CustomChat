#pragma once

#include <string>

#include "CmdJoinRoom.h"
#include "CmdResponse.h"
#include "Room.h"

namespace PublicChat
{
	std::string CmdJoinRoom::m_type = "join_room";

	CmdJoinRoom::CmdJoinRoom(const std::shared_ptr<Client>& client,
		ICmdReceiver* receiver) :
		base(receiver)
	{
	}

	CmdJoinRoom::~CmdJoinRoom()
	{
	}

	std::string CmdJoinRoom::Type()
	{
		return std::string();
	}

	void CmdJoinRoom::SetRoomId(const std::string& roomId)
	{
		m_roomId = roomId;
	}

	void CmdJoinRoom::Execute() const
	{
		// проверить существует ли комната в которую
		// пользователь хочет войти
		auto room = m_pReceiver->GetRoom(m_roomId);

		if (room == nullptr)
			room = m_pReceiver->CreateRoom(m_roomId);
		
		// добавить пользователя в эту комнату
		room->Join(m_client);

		// отправить ошибку или сообщение 
		// об успешном выполнении
		auto cmd = std::make_shared<CmdResponse>();
		auto response = cmd->ToJSON();

		m_client->Send(response);
	}
}