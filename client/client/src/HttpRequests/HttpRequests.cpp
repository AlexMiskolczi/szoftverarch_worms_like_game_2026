#include "HttpRequests\HttpReqests.h"

namespace client::networking {
	HttpRequests::HttpRequests(const std::string& baseUrl, const unsigned int port): _client(baseUrl + ":" + std::to_string(port)) {
		_client.set_max_timeout(std::chrono::seconds(90));
	}

	HttpRequests::Response HttpRequests::get(const std::string& endpoint) {
		auto res = _client.Get(endpoint.c_str());
		if (res && res->status >= 200 && res->status < 300) {
			return {true, res->body};
		}
		else if (res && !res->body.empty()) {
			std::cerr << "Error: " << res.error() << std::endl;
			return {false, res->body};
		}
		else {
			std::cerr << "Error: " << res.error() << std::endl;
			return {false, ""};
		}
	}

	HttpRequests::Response HttpRequests::post(const std::string& endpoint, const std::string& body) {
		auto res = _client.Post(endpoint.c_str(), body, "application/json");
		if (res && res->status >= 200 && res->status < 300) {
			return {true, res->body};
		}
		else if (res && !res->body.empty()) {
			std::cerr << "Error: " << res.error() << std::endl;
			return {false, res->body};
		}
		else {
			std::cerr << "Error: " << res.error() << std::endl;
			return {false, ""};
		}
	}
		

}