#include "ReqMessage.h"
#include "ResError.h"

namespace PublicChat
{
    std::string ReqMessage::m_type = "message";

    ReqMessage::ReqMessage(std::shared_ptr<Client> client, 
        IReqReceiver* receiver) :
        base(receiver),
        m_client(client)
    {
    }

    ReqMessage::~ReqMessage()
    {
    }

    void ReqMessage::Execute() const
    {
        // получить текущую комнату в 
        // которой находится пользователь
        auto roomId = m_client->GetRoom();
        auto room = m_pReceiver->GetRoom(roomId);

        if (room == nullptr)
        {
            auto res = std::make_unique<ResError>(m_client,
                "ERROR: Room not find.");
            auto response = res->ToJSON();

            m_client->Send(response);
        }
        room->Deliver(m_message);
    }

    std::string ReqMessage::Type()
    {
        return m_type;
    }
    void ReqMessage::SetMessage(const std::string& message)
    {
        m_message = message;
    }
}