#pragma once

#include <string>
#include <vector>
#include <memory>

#include <algorithm>
#include <unordered_set>

namespace models
{
    struct UserContext
    {
        int64_t userId{0};

        std::string username;

        std::string nickname;

        std::string token;

        std::string clientIp;

        std::vector<std::string> roles;

        //std::unordered_set<std::string> roles1;
        //std::unordered_set<std::string> permissions;

        /*bool isAdmin() const
        {
            for(const auto &role : roles)
            {
                if(role == "admin")
                {
                    return true;
                }
            }
            return false;
        }*/
        [[nodiscard]] bool isAdmin() const
        {
            return std::any_of(
                roles.begin(),
                roles.end(),
                [](const auto &role)
                {
                    return role == "admin";
                });
        }


        /*bool hasRole(const std::string_view role) const
        {
            return roles.find("admin") != roles.end();
            // 20
            return roles.contains("admin");
            // 17
            //return roles.find(std::string(role)) != roles.end();
        }

        bool isAdmin1() const
        {
            return hasRole("admin");
        }*/
    };

    using UserContextPtr = std::shared_ptr<UserContext>;
}