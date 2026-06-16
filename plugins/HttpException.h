#pragma once

#include <stdexcept>

class HttpException :
    public std::runtime_error
{
public:

    explicit HttpException(
        const std::string& msg)
        : std::runtime_error(msg)
    {
    }
};