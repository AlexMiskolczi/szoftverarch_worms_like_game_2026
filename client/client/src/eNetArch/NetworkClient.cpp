#pragma once
#include <enet/enet.h>
#include <atomic>
#include <thread>
#include <queue>
#include <mutex>
#include <string>
#include <iostream>
#include <functional>

namespace client::networking {
	class NetworkClient
	{
	public:
		NetworkClient() {
			_client = nullptr;
			_peer = nullptr;
			_running = false;
			_messageRepository = new MessageRepository();

		}
		~NetworkClient() {
			disconnect();
		}
		bool connect(const std::string& host, uint16_t port) {
			if (enet_initialize() != 0) {
				std::cerr << "Failed to initialize ENet." << std::endl;
				return false;
			}
			_client = enet_host_create(nullptr,1,2,0,0);
			if (_client == nullptr) {
				std::cerr << "Failed to create ENet client." << std::endl;
				enet_deinitialize();
				return false;
			}
			ENetAddress address;
			enet_address_set_host(&address, host.c_str());
			address.port = port;
			_peer = enet_host_connect(_client, &address, 2, 0);


			if (_peer == nullptr) {
				std::cerr << "Failed to connect to server." << std::endl;
				enet_host_destroy(_client);
				enet_deinitialize();
				return false;
			}
			running = true;
			networkThread = std::thread(&NetworkClient::run, this);
			return true;
		}
		void disconnect() {
			if (!running) return; running = false;

			if(networkThread.joinable()) {
				networkThread.join();
			}
			if (_peer) {
				enet_peer_disconnect(_peer, 0);
				_peer = nullptr;
			}
			if (_client) {
				enet_host_destroy(_client);
				_client = nullptr;
			}
			enet_deinitialize();
		}
		void sendMessage(NetworkMessage& message) {
			std::lock_guard<std::mutex> lock(queueMutex);
			_repository->pushOutGoingMessage(message);
		//	sendQueue.push(message);
		}
		void pollMessages(std::function<void(uint8_t, uint8_t, const std::string&)> handler) {
			_messageRepository->drainIncomingMessages([&](const NetworkMessage& msg) {
				handler(msg.messageType, msg.userId, msg.payload);
			});
		}
	private:
		void processSendQueue() {
			std::lock_guard<std::mutex> lock(_queueMutex);
			while (!repository->getOutgoingMessages().empty()) {
				const NetworkMessage& message = _repository->getOutgoingMessages().front();

				enet_uint32 flags = message.reliable ? ENET_PACKET_FLAG_RELIABLE : 0;

				// Csomag lefoglalása a teljes mérettel (1 bájt típus + payload mérete)
				ENetPacket* packet = enet_packet_create(nullptr, 1 + message.payload.size(), flags);
				if (packet) {
					packet->data[0] = message.messageType;
					std::memcpy(packet->data + 1, message.payload.data(), message.payload.size());
					enet_peer_send(_peer, message.reliable ? 0 : 1, packet);
				}

				_repository.drainOutgoingMessages([](const NetworkMessage&) {});
			}
		}
		void run() {
			ENetEvent event;
			while (running) {
				processSendQueue();
				while (enet_host_service(_client, &event, 0) > 0) {
					switch (event.type) {
					case ENET_EVENT_TYPE_CONNECT:
						std::cout << "Connected to server." << std::endl;
						break;
					case ENET_EVENT_TYPE_RECEIVE:
						if(event.packet->dataLength > 1) {
							NetworkMessage inmsg;
							inmsg.messageType = event.packet->data[0];
							inmsg.payload = std::string(reinterpret_cast<char*>(event.packet->data + 1), event.packet->dataLength - 1);
							inmsg.userId = event.packet->data[1]; // Assuming userId is the second byte
							std::lock_guard<std::mutex> lock(receiveMutex);

							_messageRepository->pushIncomingMessage(inmsg);
							//receiveQueue.push(inmsg);
						}
						enet_packet_destroy(event.packet);


						break;
					case ENET_EVENT_TYPE_DISCONNECT:
						std::cout << "Disconnected from server." << std::endl;
						running = false;
						break;
					default:
						break;
					}
				}
				
			}
		}

	};
}