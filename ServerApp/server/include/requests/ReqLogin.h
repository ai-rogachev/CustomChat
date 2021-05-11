/*
	Команда - Вход в систему
*/
#pragma once

#include <memory>
#include <string>

#include "Client.h"
#include "CommandEx.h"

namespace PublicChat
{
	class ReqLogin : public CommandEx
	{
		using base = CommandEx;
	public:
		ReqLogin(std::shared_ptr<Client> client,
			IReqReceiver* receiver);
		~ReqLogin();

		static std::string Type();
		
		// Inherited via CommandEx
		virtual void Execute() const override;

		void SetLogin(const std::string login);

	private:
		std::shared_ptr<Client> m_client;
		std::string m_login;
		static std::string m_type;
	};
}