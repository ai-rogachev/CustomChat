#include "CommandEx.h"

namespace PublicChat
{
	CommandEx::CommandEx(ICmdReceiver* receiver) :
		m_pReceiver(receiver)
	{
	}

	CommandEx::~CommandEx()
	{
	}
}