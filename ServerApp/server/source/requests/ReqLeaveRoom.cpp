
#include "ReqLeaveRoom.h"
#include "ResResponse.h"
#include "ResOtherLeaveRoom.h"
#include "ResError.h"

namespace PublicChat
{
    std::string ReqLeaveRoom::m_type = "leave_room";

    ReqLeaveRoom::ReqLeaveRoom(const std::shared_ptr<Client>& client,
        IReqReceiver* receiver) :
        base(receiver),
        m_client(client)
    {
    }

    ReqLeaveRoom::~ReqLeaveRoom()
    {
    }

    void ReqLeaveRoom::Execute() const
    {
        // получить id комнаты в которой находится сейчас клиент
        auto roomId = m_client->GetRoom();

        // получить комнату по id
        auto room = m_pReceiver->GetRoom(roomId);
        if (room == nullptr)
        {
            auto res = std::make_unique<ResError>(m_client,
                "ERROR: Leaved room not find.");
            auto response = res->ToJSON();

            m_client->Send(response);
            return;
        }

        // выйти из комнаты
        room->Leave(m_client);

        // удалить комнату если она пуста
        if (room->IsEmpty()) 
        {
            m_pReceiver->RemoveRoom(roomId);
        }
        else 
        {
            // оповестить других о новом 
            // пользователе в комнате
            auto cmd1 = std::make_unique<ResOtherLeaveRoom>(m_client->GetName());
            auto response1 = cmd1->ToJSON();

            room->Deliver(response1);
        }
        // отправить ответ
        auto cmd = std::make_shared<ResResponse>(m_type);
        auto response = cmd->ToJSON();

        m_client->Send(response);
    }

    std::string ReqLeaveRoom::Type()
    {
        return m_type;
    }
}