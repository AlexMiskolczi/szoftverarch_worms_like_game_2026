#pragma once
#include "eNetArch/NetworkClient.h"
#include "eNetArch/AuthService.h"
namespace client::networking {
	AuthService::AuthService(){}

	bool AuthService::login(const std::string& username, const std::string& password) {
		//NOT IMPLEMENTED

		return true;
		
	}
	bool AuthService::registerUser(const std::string& username, const std::string& password) {
		//NOT IMPLEMENTED

		return true;
	}
}