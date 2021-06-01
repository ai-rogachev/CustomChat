#pragma once

#include "ChainHandler.h"
#include "Client.h"

namespace PublicChat 
{
	class ChainHandlerEncrypt : public AbstractHandler
	{
	public:
		ChainHandlerEncrypt(Client* client);

		/// <summary>
		/// Выполняется только шифровние 
		/// входящего сообщения от пользователя
		/// по его сеансовому ключу.
		/// </summary>
		/// <param name="request">Входящий запрос.</param>
		/// <returns>Расщифрованный запрос.</returns>
		std::string Handle(const std::string& request) override;

	private:
		std::string m_publicKey;
		Client* m_client;
	};
}