#pragma once

#include <string>

#include "ReqJoinRoom.h"
#include "ResJoinRoom.h"
#include "ResOtherJoinRoom.h"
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

		// оповестить других о новом 
		// пользователе в комнате
		auto cmd1 = std::make_unique<ResOtherJoinRoom>(m_client->GetName());
		auto response1 = cmd1->ToJSON();
		
		room->Deliver(response1);

		// отправить ошибку или сообщение 
		// об успешном выполнении
		auto cmd2 = std::make_unique<ResJoinRoom>(room);
		auto response2 = cmd2->ToJSON();

		m_client->Send(response2);
	}
}