/*
*/
#pragma once

#include <string>
#include <memory>

#include "Client.h"
#include "Command.h"

namespace PublicChat
{
	class CmdError : public Command
	{
	public:
		CmdError(
			std::shared_ptr<Client> client,
			std::string error);
		~CmdError();

		// Inherited via Command
		virtual void Execute() const override;
		virtual std::string ToJSON() override;

		static std::string Type();

	private:
		std::string m_error;
		std::shared_ptr<Client> m_client;

		static std::string m_type;
	};

}