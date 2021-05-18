
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "ResJoinRoom.h"

namespace PublicChat
{
	std::string ResJoinRoom::m_type = "res_join_room";

	ResJoinRoom::ResJoinRoom(Room* room) :
		m_room(room)
	{
	}

	ResJoinRoom::~ResJoinRoom()
	{
	}

	void ResJoinRoom::Execute() const
	{
	}

	std::string ResJoinRoom::ToJSON()
	{
		rapidjson::Value jsonVal;
		rapidjson::Document doc;
		rapidjson::StringBuffer buffer;

		auto& allocator = doc.GetAllocator();
		doc.SetObject();

		jsonVal.SetString(m_type.c_str(), allocator);
		doc.AddMember("type", jsonVal, allocator);

		// сформировать масси пользователей в комнате
		auto users = m_room->GetParticipants();

		rapidjson::Value array(rapidjson::kArrayType);
		for (auto& user : users)
		{
			rapidjson::Value item;
			item.SetString(user.c_str(), allocator);
			array.PushBack(item, allocator);
		}
		doc.AddMember("users", array, allocator);
		
		// сформировать JSON
		rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
		doc.Accept(writer);

		std::string result = buffer.GetString();
		return result;
	}
}