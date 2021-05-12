
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "ResResponse.h"

namespace PublicChat
{
	std::string ResResponse::m_type = "response";

	ResResponse::ResResponse(const std::string& type)
	{
		m_resType = type;
	}

	ResResponse::~ResResponse()
	{
	}

	void ResResponse::Execute() const
	{
	}

	std::string ResResponse::ToJSON()
	{
		rapidjson::Value jsonVal;
		rapidjson::Document doc;
		rapidjson::StringBuffer buffer;

		auto& allocator = doc.GetAllocator();

		doc.SetObject();

		jsonVal.SetString(m_resType.c_str(), allocator);
		doc.AddMember("type", jsonVal, allocator);

		rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
		doc.Accept(writer);

		std::string result = buffer.GetString();
		return result;
	}
}