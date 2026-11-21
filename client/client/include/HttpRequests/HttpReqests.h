#pragma once 
#include <string>
#include "HttpRequests/httplib.h"

namespace client::networking {
	class HttpRequests
	{
	public:

		struct Response {
			bool success;
			std::string msg;
		};

		HttpRequests(const std::string& baseUrl, unsigned int port);
		Response get(const std::string& endpoint);
		Response post(const std::string& endpoint, const std::string& body);

	private:
		httplib::Client _client;
	};

}