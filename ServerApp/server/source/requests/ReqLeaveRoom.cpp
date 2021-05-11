#include "ReqLeaveRoom.h"

namespace PublicChat
{
    ReqLeaveRoom::ReqLeaveRoom(std::shared_ptr<Client> client,
        IReqReceiver* receiver) :
        base(receiver)
    {
    }

    ReqLeaveRoom::~ReqLeaveRoom()
    {
    }

    void ReqLeaveRoom::Execute() const
    {
    }

    std::string ReqLeaveRoom::Type()
    {
        return std::string();
    }
}