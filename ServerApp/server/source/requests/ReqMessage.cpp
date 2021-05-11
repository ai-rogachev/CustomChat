#include "ReqMessage.h"

namespace PublicChat
{
    ReqMessage::ReqMessage(std::shared_ptr<Client> client, IReqReceiver* receiver) :
        base(receiver)
    {
    }

    ReqMessage::~ReqMessage()
    {
    }

    void ReqMessage::Execute() const
    {
    }

    std::string ReqMessage::Type()
    {
        return std::string();
    }
}