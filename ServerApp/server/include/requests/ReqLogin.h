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
		virtual void Execute() override;

		void SetLogin(const std::string login);
		void SetPublicKey(const std::string key);

	private:
		/// <summary>
		/// Обмен секретным ключом при логировании
		/// пользователя. Используется алгоритм 
		/// Elliptic-curve Diffie–Hellman (ECDH).
		/// Клиент отправляет свой публичный ключ,
		/// на его основе вычисляется общий ключ.
		/// После чего клиент получает публичный ключ
		/// сервера и также вычисляет общий ключ.
		/// </summary>
		/// <returns>Публичный ключ сервера в формате HEX.</returns>
		std::string CalcSessionKey();

	private:
		std::shared_ptr<Client> m_client;
		std::string m_login;
		std::string m_clientPublicKey;

		static std::string m_type;
	};
}