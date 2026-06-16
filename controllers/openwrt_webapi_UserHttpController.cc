#include "openwrt_webapi_UserHttpController.h"
#include "models/RequestContext.h"

using namespace openwrt::webapi;
using namespace models;

// Add definition of your processing function here

void UserHttpController::login(const HttpRequestPtr &req,
           std::function<void (const HttpResponsePtr &)> &&callback,
           std::string &&userId,
           const std::string &password)
{
    LOG_DEBUG<<"User "<<userId<<" login";
    //认证算法，读数据库，验证身份等...
    //...
    Json::Value ret;
    ret["result"]="ok";
    ret["token"]=drogon::utils::getUuid();
    const auto resp=HttpResponse::newHttpJsonResponse(ret);
    callback(resp);
}

void UserHttpController::getInfo(const HttpRequestPtr &req,
             std::function<void (const HttpResponsePtr &)> &&callback,
             const std::string &userId,
             const std::string &token) {
    LOG_DEBUG<<"User "<<userId<<" get his information";

    // 获取上下文
    const auto user = RequestContext::getUser(req);


    //验证token有效性等
    //读数据库或缓存获取用户信息
    Json::Value ret;
    ret["result"]="ok";
    ret["user_name"]="Jack";
    ret["user_id"]=userId;
    ret["gender"]=1;
    if (user) {
        // 从上下文获取信息
        ret["userId"] = static_cast<Json::Int64>(user->userId);
        ret["username"] = user->username;
        ret["nickname"] = user->nickname;
    }


    // 中文会乱码
    /*const auto resp=HttpResponse::newHttpJsonResponse(ret);
    callback(resp);*/

    // 使用 Json::StreamWriterBuilder
    Json::StreamWriterBuilder builder;
    builder["emitUTF8"] = true;  // 最关键
    builder["indentation"] = ""; // 不要缩进，可选

    std::string jsonStr = Json::writeString(builder, ret);

    const auto resp = drogon::HttpResponse::newHttpResponse();
    resp->setContentTypeCode(drogon::CT_APPLICATION_JSON);
    resp->setBody(jsonStr);
    callback(resp);
}