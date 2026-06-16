/**
 *
 *  openwrt_webapi_MyMiddleware.cc
 *
 */

#include "openwrt_webapi_MyMiddleware.h"

using namespace drogon;
using namespace openwrt::webapi;

void MyMiddleware::invoke(const HttpRequestPtr &req,
                          MiddlewareNextCallback &&nextCb,
                          MiddlewareCallback &&mcb)
{
    const std::string &origin = req->getHeader("origin");
    if (origin.find("www.some-evil-place.com") != std::string::npos)
    {
        // 直接拦截，不进入内层
        mcb(HttpResponse::newNotFoundResponse(req));
        return;
    }
    // 调用内层（前置处理结束）
    // 前置处理
    LOG_DEBUG << "MyMiddleware: before handler";
    nextCb([mcb = std::move(mcb), origin](const HttpResponsePtr &resp) {
        // 内层返回后执行后置处理
        resp->addHeader("Access-Control-Allow-Origin", origin);
        resp->addHeader("Access-Control-Allow-Credentials", "true");
        // 后置处理
        LOG_DEBUG << "MyMiddleware: after handler";
        mcb(resp);
    });
}
