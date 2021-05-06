/*
	Реализация паттерна - Команда

	От пользователя поступают команды 
	после чего они выполняются через команду на сервере
*/
#pragma once

namespace PublicChat
{
	class Command
	{
	public:
		virtual ~Command();
		virtual void Execute() const = 0;
	};
}