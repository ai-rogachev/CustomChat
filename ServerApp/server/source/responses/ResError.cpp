
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "ResError.h"

namespace PublicChat
{
	std::string ResError::m_type = "error";

	ResError::ResError(std::shared_ptr<Client> client, 
		std::string error) :
		m_client(client),
		m_error(error)
	{
	}

	ResError::~ResError()
	{
	}

	void ResError::Execute() const
	{
		m_client->Send(m_error);
	}
	std::string ResError::ToJSON()
	{
		rapidjson::Value jsonVal;
		rapidjson::Document doc;
		rapidjson::StringBuffer buffer;

		auto& allocator = doc.GetAllocator();

		doc.SetObject();

		jsonVal.SetString(m_type.c_str(), allocator);
		doc.AddMember("type", jsonVal, allocator);

		jsonVal.SetString(m_error.c_str(), allocator);
		doc.AddMember("text", jsonVal, allocator);

		rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
		doc.Accept(writer);

		std::string result = buffer.GetString();
		return result;

	}
}