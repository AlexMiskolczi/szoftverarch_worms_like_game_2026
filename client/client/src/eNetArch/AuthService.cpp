#pragma once
#include "NetworkClient.h"
#include "AuthService.h"

namespace client::networking {
	AuthService::AuthService(NetworkClient& networkClient) : _networkClient(networkClient) {}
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