#pragma once 

#include <string>
#include <mutex>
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
		
	protected:
		std::mutex m_mutex;

	private:
		IChainHandler* m_nextHandler;
	};
}