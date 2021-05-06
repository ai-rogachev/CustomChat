/*
	Команда - Вход в систему
*/
#pragma once

#include "CommandEx.h"

namespace PublicChat
{
	class CmdLogin : public CommandEx
	{
		using base = CommandEx;
	public:
		CmdLogin(
			std::shared_ptr<Client> client,
			ICmdReceiver* receiver);
		~CmdLogin();

		// Inherited via CommandEx
		virtual void Execute() const override;

		void SetLogin(const std::string login);
		static std::string Type();

	private:
		std::shared_ptr<Client> m_client;
		std::string m_login;
	};
}