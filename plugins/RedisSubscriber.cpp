#include "RedisSubscriber.h"

#include <trantor/utils/Logger.h>

#include "RedisConfig.h"
#include "TimeUtil.h"

using namespace sw::redis;

RedisSubscriber::RedisSubscriber()
{
    sw::redis::ConnectionOptions opts;

    opts.host = RedisConfig::host;

    opts.port = RedisConfig::port;

    opts.password = RedisConfig::password;

    opts.db = RedisConfig::db;

    redis_ =
        std::make_shared<Redis>(opts);
}

RedisSubscriber&
RedisSubscriber::instance()
{
    static RedisSubscriber obj;

    return obj;
}

void RedisSubscriber::start() const {
    std::thread(
        [this]
        {
            run();
        })
        .detach();
}

void RedisSubscriber::run() const {
    auto sub =
        redis_->subscriber();

    sub.on_message(
        [this](
            const std::string &channel,
            const std::string &msg)
        {
            LOG_INFO
                << "channel="
                << channel
                << " msg="
                << msg;

            /*handleMessage(
                channel,
                msg);*/
            this->handleMessage(channel, msg);
        });

    sub.subscribe(
        "live:event");

    while (true)
    {
        try
        {
            sub.consume();
        }
        catch (const std::exception &e)
        {
            LOG_ERROR
                << e.what();

            std::this_thread::sleep_for(
                std::chrono::seconds(1));
        }
    }
}

void RedisSubscriber::handleMessage(
    const std::string &channel,
    const std::string &msg)
{
    LOG_INFO
        << "channel="
        << channel
        << " msg="
        << msg;

    // 使用本地时间记录日志
    LOG_INFO << "[" << TimeUtil::now() << "] "
        << "channel="
        << channel
        << " msg="
        << msg;
}
