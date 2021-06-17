#include <sstream>

#include "ReqLogin.h"
#include "ResAcceptLogin.h"
#include "ResError.h"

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

	SecByteBlock privateKey;

	std::string ReqLogin::m_type = "login";

	ReqLogin::ReqLogin(std::shared_ptr<Client> client, 
		IReqReceiver* receiver) : 
		base(receiver),
		m_client(client)
	{
	}

	ReqLogin::~ReqLogin()
	{
	}

	void ReqLogin::Execute()
	{
		m_client->Login(m_login);
		if (!m_pReceiver->Login(m_client))
		{
			m_client->Logout();
			auto cmd = std::make_unique<ResError>(m_client, "ERROR: Entered login is busy.");
			auto response = cmd->ToJSON();

			m_client->Send(response, false);
			return;
		}

		auto serverPublicKey = CalcSessionKey();

		auto cmd = std::make_shared<ResAcceptLogin>();
		cmd->SetServerPublicKey(serverPublicKey);
		auto response = cmd->ToJSON();

		m_client->Send(response, false);
	}

	std::string ReqLogin::CalcSessionKey()
	{
		OID CURVE = secp256k1();
		AutoSeededRandomPool rng;

		ECDH <ECP>::Domain dhServer(CURVE);
		SecByteBlock privKey(dhServer.PrivateKeyLength());
		SecByteBlock pubKey(dhServer.PublicKeyLength());

		dhServer.GenerateKeyPair(rng, privKey, pubKey);

		// Кодируем публичный ключ сервера - hex
		std::stringstream sout;
		HexEncoder encoder(new FileSink(sout));
		encoder.Put(pubKey, pubKey.size());
		std::string serverPublicKey = sout.str();

		// JS кодирует ключ 2 байта на символ - hex
		std::string clientPublicKey;
		CryptoPP::StringSource ssource(m_clientPublicKey, true,
			new CryptoPP::HexDecoder(new CryptoPP::StringSink(clientPublicKey)
			)
		);

		// публичный ключ от клиента
		SecByteBlock shared(dhServer.AgreedValueLength());
		SecByteBlock clientKeyBlock(
			(const CryptoPP::byte*) clientPublicKey.data(),
			clientPublicKey.size());

		if(!dhServer.Agree(shared, privKey, clientKeyBlock))
			throw std::exception("Failed to reach shared secret (A)");

		std::string key;
		StringSource ss(shared, shared.size(), true,
			new HexEncoder(
				new StringSink(key)
			) // HexEncoder
		); // StringSource
		
		// Сохранить у пользователя вычесленный сеансовый ключ
		m_client->SetSessionKey(key);

		return serverPublicKey;
	}

	void ReqLogin::SetLogin(const std::string login)
	{
		m_login = login;
	}

	void ReqLogin::SetPublicKey(const std::string key)
	{
		m_clientPublicKey = key;
	}

	std::string ReqLogin::Type()
	{
		return m_type;
	}
}