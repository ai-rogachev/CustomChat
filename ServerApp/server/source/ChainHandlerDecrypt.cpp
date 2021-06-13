#include <string>

#include "ChainHandlerDecrypt.h"

#include "cryptopp/osrng.h"
#include "cryptopp/aes.h"
#include "cryptopp/eccrypto.h"
#include "cryptopp/secblock.h"
#include "cryptopp/oids.h"
// ASN1 is a namespace, not an object
#include "cryptopp/asn.h"
#include "cryptopp/integer.h"
#include "cryptopp/config_int.h"
#include "cryptopp/files.h"
#include "cryptopp/hex.h"
#include <cryptopp/rijndael.h>
#include <cryptopp/modes.h>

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

	ChainHandlerDecrypt::ChainHandlerDecrypt(std::shared_ptr<Client> client) :
		m_client(client)
	{
	}

	std::string ChainHandlerDecrypt::Handle(const std::string& request)
	{
		// Advanced Encryption Standard - 128
		// https://www.cryptopp.com/wiki/Advanced_Encryption_Standard

		auto sessionKey = m_client->GetSessionKey();
		if (sessionKey.empty() || !m_client->IsAuthorized())
			return request;

		std::string secKey;
		CryptoPP::StringSource ssource(sessionKey, true,
			new CryptoPP::HexDecoder(new CryptoPP::StringSink(secKey)
			)
		);

		std::string cryptText;
		CryptoPP::StringSource ssource1(request, true,
			new CryptoPP::HexDecoder(new CryptoPP::StringSink(cryptText)
			)
		);

		SecByteBlock key(
			(const CryptoPP::byte*) secKey.data(),
			secKey.size());

		AutoSeededRandomPool prng;
		SecByteBlock iv(0, AES::BLOCKSIZE);
		//prng.GenerateBlock(iv, iv.size());
		std::string decrypted;

		try
		{
			CBC_Mode<AES>::Decryption d;
			d.SetKeyWithIV(key, key.size(), iv);

			StringSource s(cryptText, true,
				new StreamTransformationFilter(d,
					new StringSink(decrypted)
				)
			);
		}
		catch (const std::exception& ex)
		{
		}
		return decrypted;
	}
}