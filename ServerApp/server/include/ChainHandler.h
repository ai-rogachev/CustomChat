#pragma once 

#include <string>
#include <memory>

namespace PublicChat
{
	class IChainHandler
	{
	public:
		virtual IChainHandler* SetNext(IChainHandler* handler) = 0;
		virtual std::string Handle(const std::string& request) = 0;
	};

	class AbstractHandler : public IChainHandler
	{
	public:
		AbstractHandler();

		// Inherited via IChainHandler
		virtual IChainHandler* SetNext(IChainHandler* handler) override;
		virtual std::string Handle(const std::string& request) override;

	private:
		IChainHandler* m_nextHandler;
	};
}