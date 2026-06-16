#include "RedisPub.h"
#include "RedisConfig.h"

using namespace sw::redis;

RedisPub::RedisPub()
{
    ConnectionOptions opts;

    opts.host = RedisConfig::host;

    opts.port = RedisConfig::port;

    opts.password = RedisConfig::password;

    opts.db = RedisConfig::db;

    redis_ =
        std::make_shared<Redis>(opts);
}

RedisPub&
RedisPub::instance()
{
    static RedisPub obj;

    return obj;
}

void RedisPub::publish(
    const std::string& channel,
    const std::string& message) const {
    redis_->publish(
        channel,
        message);
}
