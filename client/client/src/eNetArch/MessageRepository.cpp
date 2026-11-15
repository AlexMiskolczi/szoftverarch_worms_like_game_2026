namespace::client::networking {
	class MessageRepository
	{
	public:
		pushOutGoingMessage(const NetworkMessage& message) {
			std::lock_guard<std::mutex> lock(_outgoingMutex);
			_outgoingQueue.push(message);
		}
		pushIncomingMessage(const NetworkMessage& message) {
			std::lock_guard<std::mutex> lock(_incomingMutex);
			_incomingQueue.push(message);
		}
		drainOutgoingMessages(std::function<void(const NetworkMessage&)> handler) {
			std::lock_guard<std::mutex> lock(_outgoingMutex);
			while (!_outgoingQueue.empty()) {
				handler(_outgoingQueue.front());
				_outgoingQueue.pop();
			}
		}
		drainIncomingMessages(std::function<void(const NetworkMessage&)> handler) {
			std::lock_guard<std::mutex> lock(_incomingMutex);
			while (!_incomingQueue.empty()) {
				handler(_incomingQueue.front());
				_incomingQueue.pop();
			}
		}

}