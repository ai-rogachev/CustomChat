#pragma once

#include "CommandEx.h"

namespace PublicChat
{
	class ReqMessage : public CommandEx
	{
		using base = CommandEx;
	public:
		ReqMessage(std::shared_ptr<Client> client,
			IReqReceiver* receiver);
		~ReqMessage();

		// Inherited via CommandEx
		virtual void Execute() const override;

		static std::string Type();
	};

}