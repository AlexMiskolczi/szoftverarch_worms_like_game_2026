#include "eNetArch/MessageRepository.h"
#include  <mutex>

namespace client::networking {
	
	void MessageRepository::pushOutgoingMessage(const NetworkMessage& message) {
		std::lock_guard<std::mutex> lock(_outgoingMutex);
		_outgoingQueue.push(message);
	}
	void MessageRepository::pushIncomingMessage(const NetworkMessage& message) {
		std::lock_guard<std::mutex> lock(_incomingMutex);
		_incomingQueue.push(message);
	}
	void MessageRepository::drainOutgoingMessages(std::function<void(const NetworkMessage&)> handler) {
		std::lock_guard<std::mutex> lock(_outgoingMutex);
		while (!_outgoingQueue.empty()) {
			handler(_outgoingQueue.front());
			_outgoingQueue.pop();
		}
	}
	void MessageRepository::drainIncomingMessages(std::function<void(const NetworkMessage&)> handler) {
		std::lock_guard<std::mutex> lock(_incomingMutex);
		while (!_incomingQueue.empty()) {
			handler(_incomingQueue.front());
			_incomingQueue.pop();
		}
	}

}