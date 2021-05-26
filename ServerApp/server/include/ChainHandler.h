#pragma once 

#include <string>
#include <memory>

namespace PublicChat
{
	class IChainHandler
	{
	public:
		virtual IChainHandler* SetNext(IChainHandler* handler) = 0;
		virtual std::shared_ptr<std::string> Handle(std::shared_ptr<std::string> requerst) = 0;
	};

	class AbstractHandler : public IChainHandler
	{
	public:
		AbstractHandler();

		// Inherited via IChainHandler
		virtual IChainHandler* SetNext(IChainHandler* handler) override;
		virtual std::shared_ptr<std::string> Handle(std::shared_ptr<std::string> requerst) override;

	private:
		IChainHandler* m_nextHandler;
	};
}