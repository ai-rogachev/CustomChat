#include "CmdLogin.h"

namespace PublicChat
{
	CmdLogin::CmdLogin(std::shared_ptr<Client> client
		, ICmdReceiver* receiver) : 
		base(receiver),
		m_client(client)
	{
	}

	CmdLogin::~CmdLogin()
	{
	}

	void CmdLogin::Execute() const
	{
		m_pReceiver->Login(m_client);
	}

	void CmdLogin::SetLogin(const std::string login)
	{
		m_login = login;
	}
	std::string CmdLogin::Type()
	{
		return std::string("login");
	}
}