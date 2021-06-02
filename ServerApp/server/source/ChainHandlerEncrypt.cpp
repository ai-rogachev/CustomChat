#include <string>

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
#include "cryptopp/modes.h"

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

	ChainHandlerEncrypt::ChainHandlerEncrypt(Client* client) :
		m_client(client)
	{
	}

	std::string ChainHandlerEncrypt::Handle(const std::string& request)
	{
		if (!m_client->IsAuthorized())
			return request;

		auto sessionKey = m_client->GetSessionKey();

		// https://www.cryptopp.com/wiki/Advanced_Encryption_Standard
		std::string secKey;
		StringSource ssource(sessionKey, true,
			new HexDecoder(new StringSink(secKey)
			)
		);

		SecByteBlock key(
			(const byte*)secKey.data(),
			secKey.size());

		AutoSeededRandomPool prng;
		SecByteBlock iv(0, AES::BLOCKSIZE);
		//prng.GenerateBlock(iv, iv.size());

		std::string encrypted;
		try
		{
			CBC_Mode<AES>::Encryption e;
			e.SetKeyWithIV(key, key.size(), iv);

			StringSource s(request, true,
				new StreamTransformationFilter(e,
					new HexEncoder(
						new StringSink(encrypted)
					)
				)
			);
		}
		catch (const std::exception& ex)
		{
		}
		return encrypted;
	}
}