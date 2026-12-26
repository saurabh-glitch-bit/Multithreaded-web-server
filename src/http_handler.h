#ifndef HTTP_HANDLER_H
#define HTTP_HANDLER_H

#include <string>
#include <sstream>
#include <fstream>
#include <thread>
#include "cache.h"

std::string build_http_response(const std::string& status, const std::string& content_type, const std::string& body, const std::string& cache_status = "MISS") {
    std::ostringstream res;
    res << "HTTP/1.1 " << status << "\r\n"
        << "Content-Type: " << content_type << "\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "X-Cache: " << cache_status << "\r\n"
        << "Connection: close\r\n\r\n"
        << body;
    return res.str();
}

std::string handle_http_request(const std::string& raw_request, LRUCache& cache) {
    std::istringstream req_stream(raw_request);
    std::string method, path, version;
    req_stream >> method >> path >> version;

    if (method != "GET") {
        return build_http_response("405 Method Not Allowed", "text/plain", "Only GET is supported.");
    }

    // API Endpoint
    if (path == "/api/status") {
        std::ostringstream json;
        json << "{\"status\":\"running\",\"thread_id\":\"" << std::this_thread::get_id() << "\"}";
        return build_http_response("200 OK", "application/json", json.str(), "BYPASS");
    }

    if (path == "/") path = "/index.html";

    // Check Cache First
    std::string cached_body;
    if (cache.get(path, cached_body)) {
        return build_http_response("200 OK", "text/html", cached_body, "HIT");
    }

    // Cache Miss -> Read from disk
    std::ifstream file("public" + path, std::ios::binary);
    if (!file.is_open()) {
        return build_http_response("404 Not Found", "text/html", "<h1>404 - Page Not Found</h1>");
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::string body = buffer.str();

    // Store in Cache for future requests
    cache.put(path, body);
    return build_http_response("200 OK", "text/html", body, "MISS");
}

#endif