/*
	Расширенная команда с возможностью 
	указать получателя и вызвать его метод
*/
#pragma once

#include <memory>

#include "Command.h"
#include "ICmdReceiver.h"

namespace PublicChat
{
	class CommandEx : public Command
	{
	public:
		CommandEx(ICmdReceiver* receiver);
		virtual ~CommandEx();
	protected:
		ICmdReceiver* m_pReceiver;
	};
}