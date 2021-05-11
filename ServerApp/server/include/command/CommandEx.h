/*
	Расширенная команда с возможностью 
	указать получателя и вызвать его метод
*/
#pragma once

#include <memory>

#include "Command.h"
#include "IReqReceiver.h"

namespace PublicChat
{
	class CommandEx : public Command
	{
	public:
		using base = CommandEx;

		CommandEx(IReqReceiver* receiver);
		virtual ~CommandEx();
	protected:
		IReqReceiver* m_pReceiver;
	};
}