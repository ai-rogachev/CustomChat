#pragma once

#include "ChainHandler.h"
#include "Client.h"

namespace PublicChat 
{
	class ChainHandlerDecrypt : public AbstractHandler
	{
	public:
		ChainHandlerDecrypt(std::shared_ptr<Client> client);

		/// <summary>
		/// Выполняется только расшифровка 
		/// входящего сообщения от пользователя
		/// по его сеансовому ключу.
		/// </summary>
		/// <param name="request">Входящий запрос в формате HEX.</param>
		/// <returns>Расщифрованный запрос.</returns>
		std::string Handle(const std::string& request) override;

	private:
		std::string m_publicKey;
		std::shared_ptr<Client> m_client;
	};
}