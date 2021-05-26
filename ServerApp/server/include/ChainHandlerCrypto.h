#pragma once

#include "ChainHandler.h"

namespace PublicChat 
{
	class ChainHandlerCrypto : public AbstractHandler
	{
	public:
		std::shared_ptr<std::string> Handle(std::shared_ptr<std::string> request) override;
	};
}