#include "RedisConfig.h"
#include <drogon/drogon.h>

std::string RedisConfig::host;
int RedisConfig::port;
std::string RedisConfig::password;
int RedisConfig::db;

bool RedisConfig::load()
{
    auto &json = drogon::app().getCustomConfig();

    auto redis =
        json["redis_pubsub"];

    host =
        redis["host"].asString();

    port =
        redis["port"].asInt();

    password =
        redis["password"].asString();

    db =
        redis["db"].asInt();

    return true;
}