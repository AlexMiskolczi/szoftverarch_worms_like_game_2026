// #pragma once
// #include <stdio.h>
// #include "eNetArch/NetworkMessage.h"
// #include "model/Event/EventTypes.h"
// #include <mutex>
// #include <queue>
// #include <vector>
//
// namespace client::networking {
// 	class MessageRepository
// 	{
// 	public:
// 		MessageRepository() = default;
// 		~MessageRepository() = default;
// 		void pushOutgoingMessage(const model::events::NetworkEvent& event);
// 		void pushIncomingMessage(const model::events::NetworkEvent& event);
// 		std::vector<model::events::NetworkEvent> pullIncomingMessages();
// 		void drainOutgoingMessages();
// 		void drainIncomingMessages();
// 		void PopIncomingMessage();
// 		void PopOutgoingMessage();
// 		std::queue<model::events::NetworkEvent> getOutgoingMessages() {
// 			std::lock_guard<std::mutex> lock(_outgoingMutex);
// 			return _outgoingQueue;
// 		}
// 		std::queue<model::events::NetworkEvent> getIncomingMessages() {
// 			std::lock_guard<std::mutex> lock(_incomingMutex);
// 			return _incomingQueue;
// 		}
//
// 	private:
// 		std::queue<model::events::NetworkEvent> _outgoingQueue;
// 		std::queue<model::events::NetworkEvent> _incomingQueue;
// 		std::mutex _outgoingMutex;
// 		std::mutex _incomingMutex;
//
// 	};
// }


#pragma once

#include <mutex>
#include <queue>
#include <vector>
#include <optional>

#include "Model/Event/EventTypes.h"

namespace client::networking {

    class MessageRepository {
    public:
        using NetworkEvent = model::events::NetworkEvent;

        MessageRepository() = default;
        ~MessageRepository() = default;

        MessageRepository(const MessageRepository&) = delete;
        MessageRepository& operator=(const MessageRepository&) = delete;

        // Outgoing
        void pushOutgoingMessage(const NetworkEvent& event);

        [[nodiscard]]
        std::optional<NetworkEvent> popOutgoingMessage();

        void drainOutgoingMessages();

        // Incoming
        void pushIncomingMessage(const NetworkEvent& event);

        [[nodiscard]]
        std::vector<NetworkEvent> pullIncomingMessages();

        void drainIncomingMessages();

    private:
        std::queue<NetworkEvent> _outgoingQueue;
        std::queue<NetworkEvent> _incomingQueue;

        std::mutex _outgoingMutex;
        std::mutex _incomingMutex;
    };

}