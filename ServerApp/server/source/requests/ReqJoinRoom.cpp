#pragma once

#include <string>

#include "ReqJoinRoom.h"
#include "ResResponse.h"
#include "Room.h"

namespace PublicChat
{
	std::string ReqJoinRoom::m_type = "join_room";

	ReqJoinRoom::ReqJoinRoom(const std::shared_ptr<Client>& client,
		IReqReceiver* receiver) :
		base(receiver),
		m_client(client)
	{
	}

	ReqJoinRoom::~ReqJoinRoom()
	{
	}

	std::string ReqJoinRoom::Type()
	{
		return m_type;
	}

	void ReqJoinRoom::SetRoomId(const std::string& roomId)
	{
		m_roomId = roomId;
	}

	void ReqJoinRoom::Execute() const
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
		auto cmd = std::make_shared<ResResponse>(m_type);
		auto response = cmd->ToJSON();

		m_client->Send(response);
	}
}