#pragma once

#include <string>

class RedisConfig
{
public:

    static bool load();

    static std::string host;
    static int port;
    static std::string password;
    static int db;
};