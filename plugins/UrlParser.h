#pragma once

#include <stdexcept>
#include <string>

struct UrlInfo
{
    std::string host;
    std::string path;
};

class UrlParser
{
public:

    static UrlInfo parse(
        const std::string& url)
    {
        UrlInfo info;

        const auto pos =
            url.find("://");

        if(pos == std::string::npos)
        {
            throw std::runtime_error(
                "invalid url");
        }

        const auto slash =
            url.find(
                '/',
                pos + 3);

        if(slash == std::string::npos)
        {
            info.host = url;
            info.path = "/";
        }
        else
        {
            info.host =
                url.substr(0, slash);

            info.path =
                url.substr(slash);
        }

        return info;
    }
};