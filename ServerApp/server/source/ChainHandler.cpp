#include "ChainHandler.h"

namespace PublicChat
{
    AbstractHandler::AbstractHandler() : m_nextHandler(nullptr)
    {
    }

    IChainHandler* AbstractHandler::SetNext(IChainHandler* handler)
    {
        this->m_nextHandler = handler;
        // ¬озврат дл€ того, чтобы можно было писать так
        // $monkey->setNext($squirrel)->setNext($dog);
        return handler;
    }

    std::shared_ptr<std::string> AbstractHandler::Handle(std::shared_ptr<std::string> request)
    {
        if (this->m_nextHandler) {
            return this->m_nextHandler->Handle(request);
        }
        return {};
    }
}