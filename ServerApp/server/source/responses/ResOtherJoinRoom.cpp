
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "ResOtherJoinRoom.h"

namespace PublicChat
{
	std::string ResOtherJoinRoom::m_type = "res_other_join_room";

	ResOtherJoinRoom::ResOtherJoinRoom(const std::string& userName)
	{
		m_userName = userName;
	}

	ResOtherJoinRoom::~ResOtherJoinRoom()
	{
	}

	void ResOtherJoinRoom::Execute() const
	{
	}

	std::string ResOtherJoinRoom::ToJSON()
	{
		rapidjson::Value jsonVal;
		rapidjson::Document doc;
		rapidjson::StringBuffer buffer;

		auto& allocator = doc.GetAllocator();

		doc.SetObject();

		jsonVal.SetString(m_type.c_str(), allocator);
		doc.AddMember("type", jsonVal, allocator);

		jsonVal.SetString(m_userName.c_str(), allocator);
		doc.AddMember("user", jsonVal, allocator);

		rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
		doc.Accept(writer);

		std::string result = buffer.GetString();
		return result;
	}
}