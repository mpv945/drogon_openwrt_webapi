/**
 *
 *  openwrt_webapi_MyMiddleware.h
 *
 */

#pragma once

#include <drogon/HttpFilter.h>
using namespace drogon;
namespace openwrt
{
namespace webapi
{

class MyMiddleware : public HttpMiddleware<MyMiddleware>
{
  public:
    MyMiddleware() {}
    void invoke(const HttpRequestPtr &req,
                MiddlewareNextCallback &&nextCb,
                MiddlewareCallback &&mcb) override;
};

}
}
