#pragma once

#include "CommandEx.h"

namespace PublicChat
{
	class ReqLogout : public CommandEx
	{
		using base = CommandEx;
	public:
		ReqLogout(std::shared_ptr<Client> client,
			IReqReceiver* receiver);
		~ReqLogout();

		// Inherited via CommandEx
		virtual void Execute() const override;
		static std::string Type();

	private:
		std::shared_ptr<Client> m_client;
		static std::string m_type;
	};

}