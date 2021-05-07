#include "CmdLogin.h"
#include "CmdAcceptLogin.h"

namespace PublicChat
{
	std::string CmdLogin::m_type = "login";

	CmdLogin::CmdLogin(std::shared_ptr<Client> client) : 
		m_client(client)
	{
	}

	CmdLogin::~CmdLogin()
	{
	}

	void CmdLogin::Execute() const
	{
		m_client->Login(m_login);

		auto cmd = std::make_shared<CmdAcceptLogin>();
		auto response = cmd->ToJSON();

		m_client->Send(response);
	}

	void CmdLogin::SetLogin(const std::string login)
	{
		m_login = login;
	}
	std::string CmdLogin::Type()
	{
		return m_type;
	}
}