#pragma once
#include <stdio.h>
#include "eNetArch/NetworkMessage.h"
#include <mutex>
#include "Model/Event/EventTypes.h"

namespace client::networking {
	class MessageRepository
	{
	public:
		MessageRepository() = default;
		~MessageRepository() = default;
		void pushOutgoingMessage(const NetworkMessage& message);


		std::vector<model::events::NetworkEvent> pullIncomingMessages() { return {}; };
		void pushOutgoingMessages(const std::vector<model::events::NetworkEvent>& events) {};

		void drainOutgoingMessages(std::function<void(const NetworkMessage&)> handler);
		void pushIncomingMessage(const NetworkMessage& message);
		void drainIncomingMessages(std::function<void(const NetworkMessage&)> handler);
		std::queue<NetworkMessage> getOutgoingMessages() {
			std::lock_guard<std::mutex> lock(_outgoingMutex);
			return _outgoingQueue;
		}
		std::queue<NetworkMessage> getIncomingMessages() {
			std::lock_guard<std::mutex> lock(_incomingMutex);
			return _incomingQueue;
		}

	private:
		std::queue<NetworkMessage> _outgoingQueue;
		std::queue<NetworkMessage> _incomingQueue;
		std::mutex _outgoingMutex;
		std::mutex _incomingMutex;

	};
}
