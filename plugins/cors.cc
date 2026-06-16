//
// Created by YCWB4646 on 2026/6/11.
//

#include <drogon/drogon.h>

using namespace drogon;

static const std::unordered_set<std::string> whitelist = {
    "http://localhost:5173",
    "https://www.example.com",
    "https://admin.example.com"
};

void registerCors()
{
    // 处理预检请求
    app().registerPreRoutingAdvice(
        [](const HttpRequestPtr &req,
           AdviceCallback &&acb,
           AdviceChainCallback &&ccb)
        {
            LOG_INFO << "开始进入跨域处理 ";
            if (req->method() == Options )
            {
                const auto resp = HttpResponse::newHttpResponse();
                //if (const auto origin = req->getHeader("Origin"); !origin.empty() && whitelist.contains(origin))
                if (const auto origin = req->getHeader("Origin"); !origin.empty() && whitelist.find(origin) != whitelist.end())
                {
                    resp->addHeader(
                        "Access-Control-Allow-Origin",
                        origin);
                }

                resp->addHeader(
                    "Access-Control-Allow-Credentials",
                    "true");

                resp->addHeader(
                    "Access-Control-Allow-Methods",
                    "GET,POST,PUT,DELETE,PATCH,OPTIONS");

                resp->addHeader(
                    "Access-Control-Allow-Headers",
                    "Authorization,"
                    "Content-Type,"
                    "X-Requested-With,"
                    "Accept,"
                    "Origin,"
                    "Cache-Control,"
                    "Pragma");

                resp->addHeader(
                    "Access-Control-Max-Age",
                    "86400");

                resp->addHeader(
                    "Vary",
                    "Origin");

                acb(resp);
                return;
            }

            ccb();
        });

    // 所有响应自动附加CORS头
    app().registerPostHandlingAdvice(
        [](const HttpRequestPtr &req,
           const HttpResponsePtr &resp)
        {
            auto origin = req->getHeader("Origin");

            if (!origin.empty())
            {
                resp->addHeader(
                    "Access-Control-Allow-Origin",
                    origin);
            }

            resp->addHeader(
                "Access-Control-Allow-Credentials",
                "true");

            resp->addHeader(
                "Access-Control-Expose-Headers",
                "Content-Length,"
                "Content-Disposition,"
                "Authorization,"
                "X-Request-Id");

            resp->addHeader(
                "Vary",
                "Origin");
        });
}
