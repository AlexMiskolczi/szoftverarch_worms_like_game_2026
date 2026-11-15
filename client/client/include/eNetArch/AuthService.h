#pragma once
#include "NetworkClient.h"

namespace client::networking {
	class AuthService
	{
	public:
		AuthService(NetworkClient& networkClient);
		bool login(const std::string& username, const std::string& password);
		bool registerUser(const std::string& username, const std::string& password);
	private:
		NetworkClient& _networkClient;
	};
}