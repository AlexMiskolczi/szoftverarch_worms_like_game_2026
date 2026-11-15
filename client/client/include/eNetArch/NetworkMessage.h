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
	struct NetworkMessage
	{
		uint8_t messageType;
		uint8_t userId;
		std::string payload;
		bool reliable;
	};
}