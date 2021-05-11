
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "CmdResponse.h"

namespace PublicChat
{
	std::string CmdResponse::m_type = "response";

	CmdResponse::CmdResponse()
	{
	}

	CmdResponse::~CmdResponse()
	{
	}

	void CmdResponse::Execute() const
	{
	}

	std::string CmdResponse::ToJSON()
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