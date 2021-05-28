#pragma once

#include "ChainHandler.h"
#include "Client.h"

namespace PublicChat 
{
	class ChainHandlerCrypto : public AbstractHandler
	{
	public:
		ChainHandlerCrypto(std::shared_ptr<Client> client);

		/// <summary>
		/// Выполняется только расшифровка 
		/// входящего сообщения от пользователя
		/// по его сеансовому ключу.
		/// </summary>
		/// <param name="request">Входящий запрос.</param>
		/// <returns>Расщифрованный запрос.</returns>
		std::shared_ptr<std::string> Handle(std::shared_ptr<std::string> request) override;

	private:
		std::string m_publicKey;
		std::shared_ptr<Client> m_client;
	};
}