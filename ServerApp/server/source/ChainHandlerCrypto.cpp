#include "ChainHandlerCrypto.h"

#include <string>



namespace PublicChat
{

	ChainHandlerCrypto::ChainHandlerCrypto(std::shared_ptr<Client> client) :
		m_client(client)
	{
	}

	std::shared_ptr<std::string> ChainHandlerCrypto::Handle(std::shared_ptr<std::string> request)
	{
		if (!m_client->IsAuthorized())
			return request;

		auto sessionKey = m_client->GetSessionKey();

		// Выполняется дешифровка входящего сообщения.
		// TODO

		return std::shared_ptr<std::string>();
	}
}