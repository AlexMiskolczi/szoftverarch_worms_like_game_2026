#pragma once
#include <enet/enet.h>
#include <atomic>
#include <thread>
#include <queue>
#include <mutex>
#include <string>
#include <iostream>
#include <functional>
#include "eNetArch/NetworkClient.h"
#include "model/Event/EventTypes.h"
#include "EventSerializer/EventSerializer.h"
namespace client::networking {
	NetworkClient::~NetworkClient() {
		disconnect();
	}
	NetworkClient::NetworkClient(const std::string& host, uint16_t port)
	{
		
		connect(host, port);
	}
	bool NetworkClient::connect(const std::string& host, uint16_t port) {
		if (enet_initialize() != 0) {
			std::cerr << "Failed to initialize ENet." << std::endl;
			return false;
		}
		_client = enet_host_create(nullptr,1,2,0,0);
		if (_client == nullptr) {
			std::cerr << "Failed to create ENet client." << std::endl;
			//enet_deinitialize();
			return false;
		}
		ENetAddress address;
		enet_address_set_host(&address, host.c_str());
		address.port = port;
		_peer = enet_host_connect(_client, &address, 2, 0);


		if (_peer == nullptr) {
			std::cerr << "Failed to connect to server." << std::endl;
			enet_host_destroy(_client);
		//	enet_deinitialize();
			return false;
		}
		running = true;
		networkThread = std::thread(&NetworkClient::run, this);
		return true;
	}
	void NetworkClient::disconnect() {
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
	//	enet_deinitialize();
	}
	
	void NetworkClient::processSendQueue() {
	//	std::lock_guard<std::mutex> lock(_queueMutex);
		while (!repository.getOutgoingMessages().empty()) {
			std::vector<uint8_t> buffer;
			const model::events::NetworkEvent& message = repository.getOutgoingMessages().front();
			std::vector<uint8_t> bytes = serializeEvent(message);
			ENetPacket* packet = enet_packet_create(bytes.data(), bytes.size(), ENET_PACKET_FLAG_RELIABLE);
			enet_peer_send(_peer, 0, packet);


			repository.PopOutgoingMessage();
		}
		//define host
	//	enet_host_flush(host);
	}
	void NetworkClient::run() {
		ENetEvent event;
		while (running) {
			processSendQueue();
			while (enet_host_service(_client, &event, 0) > 0) {
				switch (event.type) {
				case ENET_EVENT_TYPE_CONNECT:
					std::cout << "Connected to server." << std::endl;
					break;
				case ENET_EVENT_TYPE_RECEIVE:
					if (event.packet->dataLength >= 1) {
						if (auto parsedEvent = deserializeEvent(event.packet->data, event.packet->dataLength); parsedEvent.has_value()) {
							repository.pushIncomingMessage(*parsedEvent);
						}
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

}