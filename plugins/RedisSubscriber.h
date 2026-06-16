#pragma once

#include <sw/redis++/redis++.h>

class RedisSubscriber
{
public:

    static RedisSubscriber& instance();

    void start() const;
    
    static void handleMessage(
        const std::string &channel,
        const std::string &msg);

private:

    RedisSubscriber();

    void run() const;

    std::shared_ptr<sw::redis::Redis> redis_;
};