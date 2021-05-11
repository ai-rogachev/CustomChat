#include "CommandEx.h"

namespace PublicChat
{
	CommandEx::CommandEx(IReqReceiver* receiver) :
		m_pReceiver(receiver)
	{
	}

	CommandEx::~CommandEx()
	{
	}
}