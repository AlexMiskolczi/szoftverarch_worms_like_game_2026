namespace client::networking {
	class NetworkClient
	{
	public:
		NetworkClient();
		~NetworkClient();
		bool connect(const std::string& host, uint16_t port);
		void disconnect();
		void sendMessage(uint8_t messageType, const std::string& payload, bool reliable = true);
		void pollMessages(std::function<void(uint8_t, const std::string&)> handler);
	private:
		void run();
		ENetHost* _client;
		ENetPeer* _peer;
		std::atomic<bool> running;
		std::thread receiveThread;
		std::queue<NetworkMessage> sendQueue;
		std::queue<NetworkMessage> receiveQueue;
		std::function<void(uint8_t, const std::string&)> _messageHandler;
	};
}