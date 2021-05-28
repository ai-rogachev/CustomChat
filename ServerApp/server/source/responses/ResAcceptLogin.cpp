
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "ResAcceptLogin.h"

namespace PublicChat
{
	std::string ResAcceptLogin::m_type = "accept_login";

	ResAcceptLogin::ResAcceptLogin()
	{
	}

	ResAcceptLogin::~ResAcceptLogin()
	{
	}

	void ResAcceptLogin::Execute()
	{
	}

	std::string ResAcceptLogin::ToJSON()
	{
		rapidjson::Value jsonVal;
		rapidjson::Document doc;
		rapidjson::StringBuffer buffer;

		auto& allocator = doc.GetAllocator();

		doc.SetObject();

		jsonVal.SetString(m_type.c_str(), allocator);
		doc.AddMember("type", jsonVal, allocator);

		jsonVal.SetString(m_publicKey.c_str(), allocator);
		doc.AddMember("server_public_key", jsonVal, allocator);

		rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
		doc.Accept(writer);

		std::string result = buffer.GetString();
		return result;
	}
	void ResAcceptLogin::SetServerPublicKey(const std::string key)
	{
		m_publicKey = key;
	}
}