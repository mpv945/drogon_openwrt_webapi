#include "HttpClientUtil.h"
#include "HttpClientManager.h"
#include "UrlParser.h"

using namespace drogon;

Task<HttpResult>
HttpClientUtil::execute(
    const HttpRequestPtr req,
    const std::string& url,
    const bool validateCert,
    const uint32_t timeout)
{
    auto [host, path] =
        UrlParser::parse(url);

    const auto client =
        HttpClientManager::instance()
            .getClient(
                host,
                validateCert);

    req->setPath(path);

    //req->setExpiredTime(timeout);

    HttpResult ret;

    try
    {
        const auto response = co_await client->sendRequestCoro(req,timeout);

        if (response->getStatusCode() != drogon::k200OK)
        {
            ret.error = "HTTP " + std::to_string(response->getStatusCode());
            co_return ret;
        }
        const auto jsonPtr = response ->getJsonObject(); // 返回 shared_ptr<Json::Value>
        if (!jsonPtr)
        {
            LOG_WARN << "Response is not JSON";
            ret.error = "Response is not JSON";
            co_return ret;
        }
        ret.code = static_cast<int>(response->statusCode());
        ret.body = std::string(response->getBody());
        ret.jsonBody = jsonPtr;
    }
    catch (const std::exception &e)
    {
        ret.error = std::string("Error: ") + e.what();
    }

    co_return ret;
}


Task<HttpResult>
HttpClientUtil::Get(
    const std::string& url,
    const Headers& headers,
    const bool validateCert,
    const uint32_t timeout)
{
    const auto req = HttpRequest::newHttpRequest();

    req->setMethod(HttpMethod::Get);

    for(auto& [k,v] : headers)
    {
        req->addHeader(k,v);
    }

    co_return
        co_await execute(
            req,
            url,
            validateCert,
            timeout);
}


Task<HttpResult>
HttpClientUtil::Delete(
    const std::string& url,
    const Headers& headers,
    const bool validateCert,
    const uint32_t timeout)
{
    const auto req =
        HttpRequest::newHttpRequest();

    req->setMethod(HttpMethod::Delete);

    for(auto& [k,v] : headers)
    {
        req->addHeader(k,v);
    }

    co_return
        co_await execute(
            req,
            url,
            validateCert,
            timeout);
}


Task<HttpResult>
HttpClientUtil::PostJson(
    const std::string& url,
    const Json::Value& json,
    const Headers& headers,
    const bool validateCert,
    const uint32_t timeout)
{
    const auto req =
        HttpRequest::newHttpJsonRequest(
            json);

    req->setMethod(HttpMethod::Post);

    for(auto& [k,v] : headers)
    {
        req->addHeader(k,v);
    }

    co_return
        co_await execute(
            req,
            url,
            validateCert,
            timeout);
}


Task<HttpResult>
HttpClientUtil::PutJson(
    const std::string& url,
    const Json::Value& json,
    const Headers& headers,
    const bool validateCert,
    const uint32_t timeout)
{
    const auto req =
        HttpRequest::newHttpJsonRequest(
            json);

    req->setMethod(HttpMethod::Put);

    for(auto& [k,v] : headers)
    {
        req->addHeader(k,v);
    }

    co_return
        co_await execute(
            req,
            url,
            validateCert,
            timeout);
}