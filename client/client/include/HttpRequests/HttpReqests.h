#pragma once 
#include <string>
#include <iostream>
#include <stdio.h>
#include "httplib.h"

namespace client::networking {
	class HttpRequests
	{
	public:
		HttpRequests(const std::string& baseUrl, const unsigned int port);
		std::string get(const std::string& endpoint);
		std::string post(const std::string& endpoint, const std::string& body);

	private:
		httplib::Client _client;


	};

}