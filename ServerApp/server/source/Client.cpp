#include <iostream>
#include <memory>

#include "Client.h"
#include "ChainHandlerEncrypt.h"

#include "cryptopp/osrng.h"
#include "cryptopp/aes.h"
#include "cryptopp/eccrypto.h"
#include "cryptopp/secblock.h"
#include "cryptopp/oids.h"
// ASN1 is a namespace, not an object
#include "cryptopp/asn.h"
#include "cryptopp/integer.h"
#include "cryptopp/config_int.h"
#include <cryptopp/files.h>
#include <cryptopp/hex.h>

namespace PublicChat
{
	using CryptoPP::AutoSeededRandomPool;
	using CryptoPP::AutoSeededX917RNG;
	using CryptoPP::AES;
	using CryptoPP::ECP;
	using CryptoPP::ECDH;
	using CryptoPP::SecByteBlock;
	using CryptoPP::OID;
	using CryptoPP::Integer;
	using namespace CryptoPP;
	using namespace CryptoPP::ASN1;

	Client::Client(ClientType& client) : 
		m_srvClient(client),
		m_bAuthorization(false),
		m_name(""),
		m_curRoom("")
	{
	}

	void Client::Send(const std::string& response, bool protect)
	{
		std::string res = response;
		if (protect)
		{
			// Преоборазовать входящий запрос
			std::unique_ptr<IChainHandler> handler =
				std::make_unique<ChainHandlerEncrypt>(this);
			res = handler->Handle(response);
		}

		std::cout << "send message - " << res << std::endl;
		m_srvClient->SendResponse(res);
	}

	void Client::Close()
	{
	}

	void Client::Start(
		Sockets::ServerSocket::OnReceived onReceived,
		Sockets::ServerSocket::OnClosed onClosed)
	{
		m_srvClient->Start(onReceived, onClosed);
	}

	bool Client::IsAuthorized()
	{
		return m_bAuthorization;
	}

	void Client::Login(const std::string& name)
	{
		m_name = name;
		m_bAuthorization = true;
	}

	void Client::Logout()
	{
		m_name.clear();
		m_bAuthorization = false;
	}

	std::string Client::GetName()
	{
		return m_name;
	}

	void Client::SetRoom(const std::string& id)
	{
		m_curRoom = id;
	}

	std::string Client::GetRoom()
	{
		return m_curRoom;
	}

	void Client::SetSessionKey(const std::string& key)
	{
		m_sessionKey = key;
	}

	std::string Client::GetSessionKey()
	{
		return m_sessionKey;
	}
}
