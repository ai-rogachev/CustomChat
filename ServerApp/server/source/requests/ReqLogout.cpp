#include "ResResponse.h"
#include "ReqLogout.h"
#include"Room.h"

namespace PublicChat
{
	std::string ReqLogout::m_type = "logout";

	ReqLogout::ReqLogout(std::shared_ptr<Client> client, IReqReceiver* receiver) :
		base(receiver),
		m_client(client)
	{
	}

	ReqLogout::~ReqLogout()
	{
	}
	void ReqLogout::Execute() const
	{
		// удалить пользователя из списка 
		// авторизованных пользователей
		m_pReceiver->Logout(m_client);

		// отправить ошибку или сообщение 
		// об успешном выполнении
		auto cmd = std::make_shared<ResResponse>(m_type);
		auto response = cmd->ToJSON();

		m_client->Send(response);
	}
	std::string ReqLogout::Type()
	{
		return m_type;
	}
}