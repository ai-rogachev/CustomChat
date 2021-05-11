#include "ReqLogin.h"
#include "ResAcceptLogin.h"

namespace PublicChat
{
	std::string ReqLogin::m_type = "login";

	ReqLogin::ReqLogin(std::shared_ptr<Client> client, 
		IReqReceiver* receiver) : 
		base(receiver),
		m_client(client)
	{
	}

	ReqLogin::~ReqLogin()
	{
	}

	void ReqLogin::Execute() const
	{
		m_client->Login(m_login);
		m_pReceiver->Login(m_client);

		auto cmd = std::make_shared<ResAcceptLogin>();
		auto response = cmd->ToJSON();

		m_client->Send(response);
	}

	void ReqLogin::SetLogin(const std::string login)
	{
		m_login = login;
	}
	std::string ReqLogin::Type()
	{
		return m_type;
	}
}