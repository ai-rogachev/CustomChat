#include "CmdLogin.h"
#include "CmdAcceptLogin.h"

namespace PublicChat
{
	std::string CmdLogin::m_type = "login";

	CmdLogin::CmdLogin(std::shared_ptr<Client> client, 
		ICmdReceiver* receiver) : 
		base(receiver),
		m_client(client)
	{
	}

	CmdLogin::~CmdLogin()
	{
	}

	void CmdLogin::Execute() const
	{
		m_client->Login(m_login);
		m_pReceiver->Login(m_client);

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