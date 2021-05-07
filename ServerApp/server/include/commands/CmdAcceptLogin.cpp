
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "CmdAcceptLogin.h"

namespace PublicChat
{
	std::string CmdAcceptLogin::m_type = "accept_login";

	CmdAcceptLogin::CmdAcceptLogin()
	{
	}

	CmdAcceptLogin::~CmdAcceptLogin()
	{
	}

	void CmdAcceptLogin::Execute() const
	{
	}

	std::string CmdAcceptLogin::ToJSON()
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