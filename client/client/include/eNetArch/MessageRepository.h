namespace::client::networking {
	class MessageRepository
	{
	public:
		MessageRepository() = default;
		~MessageRepository() = default;
		pushOutGoingMessage(const NetworkMessage& message);

		drainOutgoingMessages(std::function<void(const NetworkMessage&)> handler);
		pushIncomingMessage(const NetworkMessage& message);
		drainIncomingMessages(std::function<void(const NetworkMessage&)> handler);
		getOutgoingMessages() {
			std::lock_guard<std::mutex> lock(_outgoingMutex);
			return _outgoingQueue;
		}
		getIncomingMessages() {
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