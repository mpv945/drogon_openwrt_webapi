#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

namespace openwrt
{
namespace webapi
{
class UserHttpController : public drogon::HttpController<UserHttpController>
{
  public:
    METHOD_LIST_BEGIN
    //要禁用，可以在 类声明宏 中加 PATH_LIST_BEGIN("")：
    // use METHOD_ADD to add your custom processing function here;
    // METHOD_ADD(UserHttpController::get, "/{2}/{1}", Get); // path is /openwrt/webapi/UserHttpController/{arg2}/{arg1}
    // METHOD_ADD(UserHttpController::your_method_name, "/{1}/{2}/list", Get); // path is /openwrt/webapi/UserHttpController/{arg1}/{arg2}/list
    // ADD_METHOD_TO(UserHttpController::your_method_name, "/absolute/path/{1}/{2}/list", Get); // path is /absolute/path/{arg1}/{arg2}/list

    // 接口定义
    /*
    "/users/{}/books/{}" // {}: 表示这个路径参数映射到处理函数的对应位置上，路径上的位置就是函数参数的位置。
    "/users/{}/books/{2}" // {1},{2}: 中间有个数字的，表示映射到数字指定的处理函数参数上。
    "/users/{user_id}/books/{book_id}"
    "/users/{1:user_id}/books/{2}" // {1:anystring},{2:xxx}: 冒号前的数字表示位置，后面的字符串没有实际作用，但可以提高程序的可读性，与{1},{2}等价。
    */
    METHOD_ADD(UserHttpController::login,"/token?userId={1}&passwd={2}",Post);
    // http://localhost:5555/openwrt/webapi/userHttpController/%E5%91%BD%E5%90%8D%E7%A9%BA%E9%97%B4/info?token=%E6%B5%8B%E8%AF%95
    // METHOD_ADD(UserHttpController::getInfo,"/{1}/info?token={2}",Get);
    // 不加 命名空间和类名作为path路径
    ADD_METHOD_TO(UserHttpController::getInfo,"/{1}/info?token={2}",Get, "openwrt::webapi::MyMiddleware");

    METHOD_LIST_END
    // your declaration of processing function maybe like this:
    // void get(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, int p1, std::string p2);
    // void your_method_name(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, double p1, int p2) const;

    // 处理的函数定义
    static void login(const HttpRequestPtr &req,
                      std::function<void (const HttpResponsePtr &)> &&callback,
                      std::string &&userId,
                      const std::string &password);

    static void getInfo(const HttpRequestPtr &req,
                        std::function<void (const HttpResponsePtr &)> &&callback,
                        const std::string &userId,
                        const std::string &token);
};
}
}
