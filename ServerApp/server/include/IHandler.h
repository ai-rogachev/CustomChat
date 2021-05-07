/*
	Реализация паттерна - Цепочка обязательств

	Цепочка обработчиков входящего или исходящего запроса
*/
#pragma once

#include <memory>
#include <string>

namespace PublicChat
{
	class IHandler
	{
	public:
		virtual std::unique_ptr<IHandler> SetNext(std::unique_ptr<IHandler> handler) = 0;
		virtual std::string Handle(std::string request) = 0;
	};
}