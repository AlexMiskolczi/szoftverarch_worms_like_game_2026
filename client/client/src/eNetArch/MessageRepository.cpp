#include "eNetArch/MessageRepository.h"
// #include  <mutex>
// #include "Model/Event/EventTypes.h"
// #include <vector>
// #include <queue>
// namespace client::networking {
// 	//**
// 	// pushOutgoingMessage() adds a NetworkEvent to the outgoing queue in a thread-safe manner.
// 	//
// 	// *
// 	void MessageRepository::pushOutgoingMessage(const model::events::NetworkEvent& event) {
// 		std::lock_guard<std::mutex> lock(_outgoingMutex);
// 		_outgoingQueue.push(event);
// 	}
// 	//*
// 	// pushIncomingMessage() adds a NetworkEvent to the incoming queue in a thread-safe manner.
// 	//
// 	//
// 	// *
// 	void MessageRepository::pushIncomingMessage(const model::events::NetworkEvent& event) {
// 		std::lock_guard<std::mutex> lock(_incomingMutex);
// 		_incomingQueue.push(event);
// 	}
//
// 	void MessageRepository::drainOutgoingMessages() {
// 		std::lock_guard<std::mutex> lock(_outgoingMutex);
// 		while (!_outgoingQueue.empty()) {
// 			_outgoingQueue.pop();
// 		}
// 	}
// 	//*
// 	// pullIncomingMessages() returns a vector of NetworkEvent objects, which we can then process and post to the event reactor.
// 	// its iteration drains the incoming queue in the MessageRepository, so we don't have to worry about processing the same message multiple times.
// 	// **
//
// 	std::vector<model::events::NetworkEvent> MessageRepository::pullIncomingMessages() {
// 		std::lock_guard<std::mutex> lock(_incomingMutex);
// 		std::vector<model::events::NetworkEvent> messages;
// 		while (!_incomingQueue.empty()) {
// 			messages.push_back(_incomingQueue.front());
// 			_incomingQueue.pop();
// 		}
// 		return messages;
// 	}
//
// 	//drain the queues
// 	void MessageRepository::PopIncomingMessage() {
// 		std::lock_guard<std::mutex> lock(_incomingMutex);
// 		if (!_incomingQueue.empty()) {
// 			_incomingQueue.pop();
// 		}
// 	}
// 	void MessageRepository::PopOutgoingMessage() {
// 		std::lock_guard<std::mutex> lock(_outgoingMutex);
// 		if (!_outgoingQueue.empty()) {
// 			_outgoingQueue.pop();
// 		}
// 	}
//
// }

#include <utility>

namespace client::networking {

    // =============================
    // OUTGOING
    // =============================

    void MessageRepository::pushOutgoingMessage(
        const NetworkEvent& event
    ) {
        std::lock_guard<std::mutex> lock(_outgoingMutex);

        _outgoingQueue.push(event);
    }

    std::optional<MessageRepository::NetworkEvent>
    MessageRepository::popOutgoingMessage() {

        std::lock_guard<std::mutex> lock(_outgoingMutex);

        if (_outgoingQueue.empty()) {
            return std::nullopt;
        }

        NetworkEvent event = std::move(
            _outgoingQueue.front()
        );

        _outgoingQueue.pop();

        return event;
    }

    void MessageRepository::drainOutgoingMessages() {
        std::lock_guard<std::mutex> lock(_outgoingMutex);

        while (!_outgoingQueue.empty()) {
            _outgoingQueue.pop();
        }
    }

    // =============================
    // INCOMING
    // =============================

    void MessageRepository::pushIncomingMessage(
        const NetworkEvent& event
    ) {
        std::lock_guard<std::mutex> lock(_incomingMutex);

        _incomingQueue.push(event);
    }

    std::vector<MessageRepository::NetworkEvent>
    MessageRepository::pullIncomingMessages() {

        std::lock_guard<std::mutex> lock(_incomingMutex);

        std::vector<NetworkEvent> messages;
        messages.reserve(_incomingQueue.size());

        while (!_incomingQueue.empty()) {

            messages.push_back(
                std::move(_incomingQueue.front())
            );

            _incomingQueue.pop();
        }

        return messages;
    }

    void MessageRepository::drainIncomingMessages() {
        std::lock_guard<std::mutex> lock(_incomingMutex);

        while (!_incomingQueue.empty()) {
            _incomingQueue.pop();
        }
    }

}