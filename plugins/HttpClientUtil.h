#pragma once

#include "HttpResult.h"

#include <drogon/drogon.h>

class HttpClientUtil
{
public:

    using Headers =
        std::unordered_map<
            std::string,
            std::string>;

public:

    static drogon::Task<HttpResult>
    Get(
    const std::string& url,
    const Headers& headers = {},
    bool validateCert = true,
    uint32_t timeout = 10);

    static drogon::Task<HttpResult>
    Delete(
        const std::string& url,
        const Headers& headers = {},
        bool validateCert = true,
        uint32_t timeout = 10);

    static drogon::Task<HttpResult>
    PostJson(
        const std::string& url,
        const Json::Value& json,
        const Headers& headers = {},
        bool validateCert = true,
        uint32_t timeout = 10);

    static drogon::Task<HttpResult>
    PutJson(
        const std::string& url,
        const Json::Value& json,
        const Headers& headers = {},
        bool validateCert = true,
        uint32_t timeout = 10);

private:

    static drogon::Task<HttpResult>
    execute(
        drogon::HttpRequestPtr req,
        const std::string& url,
        bool validateCert,
        uint32_t timeout);
};