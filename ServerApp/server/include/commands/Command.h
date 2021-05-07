/*
	Реализация паттерна - Команда

	От пользователя поступают команды 
	после чего они выполняются через команду на сервере
*/
#pragma once

#include <string>

namespace PublicChat
{
	class Command
	{
	public:
		virtual ~Command();
		virtual std::string ToJSON();
		
		virtual void Execute() const = 0;
	};
}