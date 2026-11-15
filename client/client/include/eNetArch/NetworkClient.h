namespace client::networking {
	class NetworkClient
	{
	public:
		NetworkClient();
		NetworkClient(MessageRepository* messageRepository) : _client(nullptr), _peer(nullptr), running(false), _messageRepository(messageRepository) {}
		~NetworkClient();
		bool connect(const std::string& host, uint16_t port);
		void disconnect();
		void sendMessage(uint8_t messageType, uint8_t userId, const std::string& payload, bool reliable = true);
		void pollMessages(std::function<void(uint8_t, uint8_t, const std::string&)> handler);
	private:
		void run();
		ENetHost* _client;
		ENetPeer* _peer;
		std::atomic<bool> running;
		std::thread receiveThread;
		MessageRepository _messageRepository;
		//std::queue<NetworkMessage> sendQueue;
		//std::queue<NetworkMessage> receiveQueue;
		std::function<void(uint8_t, uint8_t, const std::string&)> _messageHandler;
	};
}