/**
 *
 *  openwrt_webapi_LoginFilter.cc
 *
 */

#include "openwrt_webapi_LoginFilter.h"

#include "RequestContext.h"
#include "models/UserInfo.h"

using namespace drogon;
using namespace openwrt::webapi;
using namespace models;

// Filter 本质上是省略了后置处理操作的 Middleware，二者可混合使用。
// req：HTTP 请求对象
// fcb（FilterCallback）：拦截回调，类型为 void(HttpResponsePtr)，当请求不合法时调用，直接返回响应给客户端
// fccb（FilterChainCallback）：放行回调，类型为 void()，当请求合法时调用，通知框架继续执行下一个 Filter 或最终 Handler
void LoginFilter::doFilter(const HttpRequestPtr &req,
                         FilterCallback &&fcb,
                         FilterChainCallback &&fccb)
{
    //Edit your logic here

    // 完整路径（不含域名和查询参数）
    // 例如：/api/v1/user/123
    auto path = req->path();

    // 查询字符串（? 后面的部分）
    // 例如：name=张三&age=18
    auto query = req->query();

    // 单个查询参数
    auto name = req->getParameter("name");

    // 完整 URL（路径 + 查询字符串）
    // 例如：/api/v1/user/123?name=张三&age=18
    auto fullUrl = req->path() +
                   (req->query().empty() ? "" : "?" + req->query());

    //const std::string &origin = req->getOriginalPath();
    // 从 Host header 获取域名
    const std::string scheme = "http";
    const auto host = req->getHeader("host");

    const auto origin = scheme + "://" + host + req->path() +
                           (req->query().empty() ? "" : "?" + req->query());


    //const auto ip  = req->getPeerAddr().toIp();
    //const auto now = std::chrono::steady_clock::now();

    LOG_DEBUG<<"Origin "<<origin<<" 过滤器获取到数据";
    if (origin.find("5555") != std::string::npos)
    {
        const std::string token = req->getHeader("Authorization");
        /*if (token.empty() || token != "123456")
        {}*/

        // 解析JWT
        /*UserInfo user;
        user.username = "1001";
        user.nickname = "Jack";

        // 放入请求上下文
        req->attributes()->insert("user", user);*/

        const auto user = std::make_shared<UserContext>();
        user->userId = 1001;
        user->username = "admin";
        user->nickname = "管理员";
        user->token = token;
        user->clientIp =
            req->peerAddr().toIp();
        // 存放到上下文
        RequestContext::setUser(req, user);
        
        //Passed
        fccb();
        return;
    }
    //Check failed
    const auto res = drogon::HttpResponse::newHttpResponse();
    res->setStatusCode(k500InternalServerError);
    fcb(res);
}
