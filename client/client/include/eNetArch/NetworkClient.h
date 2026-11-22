#pragma once
#include "eNetArch/MessageRepository.h"
#include "eNetArch/NetworkMessage.h"
#include "model/Event/EventTypes.h"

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
		void sendMessage(const model::events::NetworkEvent& msg);
		void pollMessages(std::function<void(const model::events::NetworkEvent&)> handler);
		void processSendQueue();
	private:
		void run();
		ENetHost* _client;
		ENetPeer* _peer;
		std::atomic<bool> running;
		std::thread networkThread;
		//std::queue<NetworkMessage> sendQueue;
		//std::queue<NetworkMessage> receiveQueue;
		std::function<void(const model::events::NetworkEvent&)> _messageHandler;
	};
}