#pragma once

#include <drogon/HttpSimpleController.h>

using namespace drogon;

// drogon的控制器分为三种类型，HttpSimpleController,HttpController和WebSocketController
// req是Http请求的对象(被智能指针包裹)，callback是框架传给控制器的回调函数对象，控制器生成应答对象(也通过智能指针包裹)后，
// 通过callback把该对象传给drogon，然后框架会帮你把响应内容发送给浏览器，最后面的是若干参数列表...，由drogon根据映
// 射规则把Http请求中的参数映射到对应的handler的形参上，这是对应用开发是非常方便的。
class UserController : public drogon::HttpSimpleController<UserController>
{
  public:
    void asyncHandleHttpRequest(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback) override;
    PATH_LIST_BEGIN
    // list path definitions here;
    // PATH_ADD("/path", "filter1", "filter2", HttpMethod1, HttpMethod2...);
    // 使用PATH_ADD添加路径到处理函数的映射，这里映射了两个路径'/'和'/test',并在路径后面添加了对这个路径的约束。
    PATH_ADD("/",Get,Post);
    PATH_ADD("/test",Get);
    PATH_LIST_END
};
