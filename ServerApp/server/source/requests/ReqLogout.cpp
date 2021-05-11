#include "CmdLogout.h"
#include "CmdResponse.h"

namespace PublicChat
{
	CmdLogout::CmdLogout(std::shared_ptr<Client> client, ICmdReceiver* receiver)
	{
	}
	CmdLogout::~CmdLogout()
	{
	}
	void CmdLogout::Execute() const
	{
		// получить id текущей комнаты 

		// получить конмнату в которой 
		// находится текущий пользователь

		// удалить пользователя из комнаты

		// удалить пользователя из списка 
		// авторизованных пользователей

		// отправить ошибку или сообщение 
		// об успешном выполнении

		auto cmd = std::make_shared<CmdResponse>();
		auto response = cmd->ToJSON();

		m_client->Send(response);
	}
}