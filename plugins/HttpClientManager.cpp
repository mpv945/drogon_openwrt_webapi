#include "HttpClientManager.h"

using namespace drogon;

HttpClientManager&
HttpClientManager::instance()
{
    static HttpClientManager obj;

    return obj;
}

HttpClientPtr
HttpClientManager::getClient(
    const std::string& host,
    const bool validateCert)
{
    const std::string key =
        host +
        (validateCert
             ? "#verify"
             : "#insecure");

    {
        std::shared_lock lock(mutex_);

        const auto it =
            clients_.find(key);

        if(it != clients_.end())
        {
            return it->second;
        }
    }

    std::unique_lock lock(mutex_);

    const auto it =
        clients_.find(key);

    if(it != clients_.end())
    {
        return it->second;
    }

    auto client =
        drogon::HttpClient::newHttpClient(
            host,
            nullptr,
            false,
            validateCert);

    clients_[key] = client;

    return client;
}