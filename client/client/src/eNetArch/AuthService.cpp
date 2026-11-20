#pragma once
#include "eNetArch/NetworkClient.h"
#include "eNetArch/AuthService.h"
namespace client::networking {
	AuthService::AuthService(){}

	bool AuthService::login(const std::string& username, const std::string& password) {
		NetworkMessage msg;
		msg.messageType = 1;
		msg.payload = username + ":" + password;
		msg.reliable = true;
		_networkClient.sendMessage(msg);
		return true;
	}
	bool AuthService::registerUser(const std::string& username, const std::string& password) {
		NetworkMessage msg;
		msg.messageType = 2;
		msg.payload = username + ":" + password;
		msg.reliable = true;
		_networkClient.sendMessage(msg);
		return true;
	}
}