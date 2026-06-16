#pragma once

#include <shared_mutex>
#include <drogon/drogon.h>

class HttpClientManager
{
public:

    static HttpClientManager&
    instance();

    drogon::HttpClientPtr
    getClient(
        const std::string& host,
        bool validateCert);

private:

    HttpClientManager() = default;

private:

    std::unordered_map<
        std::string,
        drogon::HttpClientPtr> clients_;

    std::shared_mutex mutex_;
};