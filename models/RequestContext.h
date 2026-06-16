#pragma once

#include <drogon/HttpRequest.h>
#include "UserContext.h"

namespace models
{
    class RequestContext
    {
    public:

        static constexpr auto USER_KEY =
            "__USER_CONTEXT__";

        static void setUser(
            const drogon::HttpRequestPtr &req,
            const UserContextPtr &user)
        {
            req->attributes()->insert(
                USER_KEY,
                user
            );
        }

        static UserContextPtr getUser(
            const drogon::HttpRequestPtr &req)
        {
            if(req->attributes()->find(USER_KEY))
            {
                return req->attributes()
                    ->get<UserContextPtr>(USER_KEY);
            }

            return nullptr;
        }

        static UserContextPtr getUserOrThrow(
            const drogon::HttpRequestPtr &req)
        {
            auto user = getUser(req);

            if (!user)
            {
                throw std::runtime_error(
                    "User not authenticated");
            }

            return user;
        }
    };
}