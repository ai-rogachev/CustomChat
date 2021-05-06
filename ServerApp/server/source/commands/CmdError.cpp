#include "CmdError.h"

namespace PublicChat
{
	CmdError::CmdError(std::shared_ptr<Client> client, 
		std::string error) :
		m_client(client),
		m_error(error)
	{
	}

	CmdError::~CmdError()
	{
	}

	void CmdError::Execute() const
	{
		m_client->Send(m_error);
	}
}