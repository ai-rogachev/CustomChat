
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

	void ResAcceptLogin::Execute() const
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

		rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
		doc.Accept(writer);

		std::string result = buffer.GetString();
		return result;
	}
}