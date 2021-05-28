/*
*/
#pragma once

#include "Command.h"
#include "Client.h"

namespace PublicChat
{
	class ResAcceptLogin : public Command
	{
	public:
		ResAcceptLogin();
		~ResAcceptLogin();

		// Inherited via Command
		virtual void Execute() override;
		virtual std::string ToJSON() override;

		void SetServerPublicKey(const std::string key);

	private:
		static std::string m_type;
		std::string m_publicKey;
	};
}