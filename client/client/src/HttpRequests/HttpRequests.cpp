#include "HttpRequests.h"
namespace client::networking {
	HttpRequests::HttpRequests(const std::string& baseUrl, const unsigned int port) {
		_client = httplib::Client("" + baseUrl + ":" + std::to_string(port));
	}
	HttpRequests::get(const std::string& endpoint) {
		auto res = _client.Get(endpoint.c_str());
		if (res && res->status == 200) {
			return res->body;
		}
		else {
			std::cerr << "Error: " << res.error() << std::endl;
			return "";
		}
	}
	HttpRequests::post(const std::string& endpoint, const std::string& body) {
		auto res = _client.Post(endpoint.c_str(), body, "application/json");
		if (res && res->status == 200) {
			return res->body;
		}
		else {
			std::cerr << "Error: " << res.error() << std::endl;
			return "";
		}
	}
		

}