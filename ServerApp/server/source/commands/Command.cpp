/*
*/

#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include "Command.h"

namespace PublicChat
{
	Command::~Command()
	{
	}

	std::string Command::ToJSON()
	{
		return std::string();
	}
}
