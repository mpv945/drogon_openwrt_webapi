#pragma once

#include <string>
#include <cstdint>

#include <json/json.h>

namespace models
{
    struct UserInfo
    {
        int64_t userId{0};

        std::string username;

        std::string nickname;

        std::string email;

        std::string mobile;

        int gender{0};

        std::string avatar;

        bool enabled{true};

        [[nodiscard]]
        Json::Value toJson() const
        {
            Json::Value json;

            json["userId"] =
                static_cast<Json::Int64>(userId);

            json["username"] =
                username;

            json["nickname"] =
                nickname;

            json["email"] =
                email;

            json["gender"] =
                gender;

            return json;
        }
    };
}