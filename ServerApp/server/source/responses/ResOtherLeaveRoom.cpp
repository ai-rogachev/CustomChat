
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "ResOtherLeaveRoom.h"

namespace PublicChat
{
	std::string ResOtherLeaveRoom::m_type = "res_other_leave_room";

	ResOtherLeaveRoom::ResOtherLeaveRoom(const std::string& userName)
	{
		m_userName = userName;
	}

	ResOtherLeaveRoom::~ResOtherLeaveRoom()
	{
	}

	void ResOtherLeaveRoom::Execute() const
	{
	}

	std::string ResOtherLeaveRoom::ToJSON()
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