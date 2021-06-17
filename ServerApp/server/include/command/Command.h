/*
	Реализация паттерна - Команда

	От пользователя поступают команды 
	после чего они выполняются через команду на сервере
*/
#pragma once

#include <mutex>
#include <string>

namespace PublicChat
{
	class Command
	{
	public:
		virtual ~Command();
		virtual std::string ToJSON();
		virtual void Execute() = 0;

	protected:
		std::mutex m_mutex;
	};
}