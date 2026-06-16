#pragma once

#include <sw/redis++/redis++.h>

class RedisPub
{
public:

    static RedisPub& instance();

    void publish(
        const std::string& channel,
        const std::string& message) const;

private:

    RedisPub();

    std::shared_ptr<sw::redis::Redis> redis_;
};