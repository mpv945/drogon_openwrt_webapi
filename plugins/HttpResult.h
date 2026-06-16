#pragma once

#include <json/json.h>

struct HttpResult
{
    int code{0};

    std::string body;

    std::shared_ptr<Json::Value> jsonBody;

    std::string error;

    [[nodiscard]] bool success() const
    {
        return error.empty() &&
               code >= 200 &&
               code < 300;
    }

    [[nodiscard]] Json::Value json() const
    {
        Json::Value root;

        if(body.empty())
        {
            return root;
        }

        const Json::CharReaderBuilder builder;

        std::string errs;

        std::stringstream ss(body);

        Json::parseFromStream(
            builder,
            ss,
            &root,
            &errs);

        return root;
    }
};