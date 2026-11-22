#pragma once
#include "eNetArch/MessageRepository.h"
#include "eNetArch/NetworkMessage.h"
namespace client::networking {
	class NetworkClient
	{
	public:
		MessageRepository repository;

		NetworkClient() = default;
		NetworkClient(const std::string& host, uint16_t port);
		~NetworkClient();
		bool connect(const std::string& host, uint16_t port);
		void disconnect();
		void sendMessage(NetworkMessage& msg);
		void pollMessages(std::function<void(uint8_t, uint8_t, const std::string&)> handler);
		void processSendQueue();
	private:
		void run();
		ENetHost* _client;
		ENetPeer* _peer;
		std::atomic<bool> running;
		std::thread networkThread;
		//std::queue<NetworkMessage> sendQueue;
		//std::queue<NetworkMessage> receiveQueue;
		std::function<void(uint8_t, uint8_t, const std::string&)> _messageHandler;
	};
}