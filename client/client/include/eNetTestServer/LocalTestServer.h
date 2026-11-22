#pragma once

#include <enet/enet.h>
#include <thread>
#include <atomic>
#include <chrono>
#include <iostream>
#include "EventSerializer/EventSerializer.h"
#include <windows.h>
namespace client::networking {

    class LocalTestServer {
    public:
        LocalTestServer(uint16_t port = 7777) : _port(port) {}

        ~LocalTestServer() {
            stop();
        }

        void start() {
            if (_running.exchange(true)) return;

            _thread = std::thread([this]() {
                ENetAddress address;
                address.host = ENET_HOST_ANY;
                address.port = _port;

                ENetHost* server = enet_host_create(&address, 4, 2, 0, 0);
                if (!server) {
                    std::cerr << "[TestServer] Nem sikerult elinditani a szervert a " << _port << " porton!\n";
                    OutputDebugStringA("nincs szerver");
                    return;
                }

                std::cout << "[TestServer] Elindult a " << _port << " porton.\n";
                OutputDebugStringA("van  szerver");

                ENetEvent event;

                while (_running.load()) {
                    while (enet_host_service(server, &event, 20) > 0) {
                        if (event.type == ENET_EVENT_TYPE_CONNECT) {
                            std::cout << "[TestServer] Kliens csatlakozott! Teszt csomagok kuldese...\n";
                            OutputDebugStringA("kliens csati");

                            sendTestSequence(server, event.peer);
                        }
                        else if (event.type == ENET_EVENT_TYPE_RECEIVE) {
                            std::cout << "[TestServer] Kliens uzenetet kuldott (" << event.packet->dataLength << " bajt)\n";
                            OutputDebugStringA("kliens uzit kuldott");

                            enet_packet_destroy(event.packet);
                        }
                    }
                }

                enet_host_destroy(server);
                });
        }

        void stop() {
            if (_running.exchange(false) && _thread.joinable()) {
                _thread.join();
            }
        }

    private:
        void sendEvent(ENetHost* server, ENetPeer* peer, const client::model::events::NetworkEvent& ev) {
            auto bytes = serializeEvent(ev);
            ENetPacket* packet = enet_packet_create(bytes.data(), bytes.size(), ENET_PACKET_FLAG_RELIABLE);
            enet_peer_send(peer, 0, packet);
            enet_host_flush(server);
        }

        // Amint a kliens csatlakozik, beküldi neki ezeket a teszteseményeket:
        void sendTestSequence(ENetHost* server, ENetPeer* peer) {
            using namespace client::model::events;

            // 1. InitEvent
            sendEvent(server, peer, InitEvent{
                1001, 0, {100.f, 50.f},
                1002, 1, {600.f, 50.f}
                });

            std::this_thread::sleep_for(std::chrono::milliseconds(500));

            // 2. StartRoundEvent
            sendEvent(server, peer, StartRoundEvent{ 1001 });

            std::this_thread::sleep_for(std::chrono::milliseconds(500));

            // 3. SpawnProjectileEvent
            sendEvent(server, peer, SpawnProjectileEvent{
                {120.f, 60.f}, {1.f, -0.5f}, 500.f, 1001, 35.f, "bazooka_rocket.png"
                });
        }

        uint16_t _port;
        std::atomic<bool> _running{ false };
        std::thread _thread;
    };

}