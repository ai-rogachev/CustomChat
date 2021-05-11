#pragma once

#include "CommandEx.h"

namespace PublicChat
{
	class ReqCreateRoom : public CommandEx
	{
		using base = CommandEx;
	public:
		ReqCreateRoom(std::shared_ptr<Client> client,
			IReqReceiver* receiver);
		~ReqCreateRoom();

		// Inherited via CommandEx
		virtual void Execute() const override;

		static std::string Type();
	};

}