//
// Created by YCWB4646 on 2026/6/12.
//

#include "UserControllerDbClient.h"

// ORM 需要
#include <drogon/orm/Mapper.h>
#include <drogon/orm/CoroMapper.h>
// 动态条件
#include <drogon/orm/Criteria.h>
#include <drogon/orm/Exception.h>

#include "../models/UsersJs.h"
#include "plugins/HttpClientUtil.h"
#include "plugins/RedisPub.h"


#include <json/json.h>

#include "plugins/HttpException.h"


using namespace drogon;
using namespace drogon::orm;



    // -------------------------------------------------------
    // GET /api/v1/users/{id}
    // -------------------------------------------------------
    Task<> UserControllerDbClient::getUserById(
    HttpRequestPtr req,
    const std::function<void(const HttpResponsePtr &)> callback,
    uint64_t id) {
        if (id == 0)
        {
            callback(common::fail(common::ERR_PARAM, "id 不合法"));
            co_return;
        }

        const auto db = app().getDbClient("default");
        try
        {
            /*const auto result = co_await db->execSqlCoro(
                    "SELECT id, name, email, age, status, created_at, updated_at"
                    " FROM users WHERE id = ? LIMIT 1",
                    id);
                    */

            const auto result = co_await db->execSqlCoro(
                "SELECT id, username, age, create_time FROM users_js WHERE id = ?",
                id);

            if (result.empty())
            {
                callback(common::fail(common::ERR_NOT_FOUND, "用户不存在",
                                   HttpStatusCode::k404NotFound));
                co_return;
            }

            const auto &row = result[0];
            Json::Value data;
            data["id"]         = row["id"].as<Json::UInt64>();
            data["name"]       = row["username"].as<std::string>();
            //data["email"]      = row["email"].as<std::string>();
            data["age"]        = row["age"].isNull() ? Json::Value() : row["age"].as<int>();
            //data["status"]     = row["status"].as<int>();
            data["created_at"] = row["create_time"].as<std::string>();
            //data["updated_at"] = row["updated_at"].as<std::string>();

            callback(common::success(data));
        }
        catch (const DrogonDbException &e)
        {
            LOG_ERROR << "getUserById DB error: " << e.base().what();
            callback(common::fail(common::ERR_DB, "数据库错误",
                               HttpStatusCode::k500InternalServerError));
        }
    }


    Task<> UserControllerDbClient::getUserOrmById(HttpRequestPtr req,
                   const std::function<void(const HttpResponsePtr &)> callback,
                   const uint64_t id)
    {

        // 打印请求体 JSON
        auto reqJson = req->getJsonObject();
        if (reqJson)
        {
            LOG_DEBUG << "Request body: " << reqJson->toStyledString();
        }
        else
        {
            LOG_WARN << "Request body is not valid JSON: "
                     << req->getBody();
        }
        // 打印响应 JSON
        //auto resp = HttpResponse::newHttpJsonResponse(json);
        //LOG_DEBUG << "Response: " << json.toStyledString();

        if (id == 0)
        {
            callback(common::fail(common::ERR_PARAM, "id 不合法"));
            co_return;
        }

        const auto db = app().getDbClient("default");
        CoroMapper<drogon_model::test::UsersJs> mapper(db);

        try
        {
            // 获取默认的redis客户端
            const auto redis = drogon::app().getRedisClient("default");

            // 设置
            redis->execCommandAsync(
                [](const nosql::RedisResult &r) {
                    LOG_INFO << "SET OK";
                },
                [](const std::exception &e) {
                    LOG_ERROR << e.what();
                },
                //"SET live:1001 online"); // 带过期时间： SET live:1001 online EX 3600
                "SET cpp:live:%d %s EX %d", // %s 就传字符串，%d必须传数字
                1001, //roomId,
                "online",//status.c_str(),
                3600);

            // 通过协程获取值到外面使用
            const auto status = co_await getRoomStatus(1001);
            LOG_INFO << "获取到redis数据状态值=" << status;

            // 协程调用
            co_await testRedis();

            // (不支持订阅和pub）
            /*RedisPub::publish(
                "live:event",
                R"({"cmd":"start","roomId":1001})");
                */
            // 新的方式
            RedisPub::instance().publish(
            "live:event",
            R"({
                "cmd":"live_start",
                "roomId":1001
            })");


            // 测试http请求
            HttpClientUtil::Headers headersGet;
            headersGet["Accept"] =
               "application/json";
            auto result = co_await HttpClientUtil::Get("https://jsonplaceholder.typicode.com/posts/1",headersGet);

            Json::Value root;

            root["code"] =
                result.code;

            root["body"] =
                result.body;
            auto jsonResp = result.jsonBody;
            if (jsonResp)
            {
                LOG_DEBUG << "Response:\n" << jsonResp->toStyledString();

                // 解析字段
                int         id1     = (*jsonResp)["id"].asInt();
                std::string title  = (*jsonResp)["title"].asString();
                std::string body   = (*jsonResp)["body"].asString();

                LOG_INFO << "id="    << id1;
                LOG_INFO << "title=" << title;
                LOG_INFO << "body="  << body;
            }

            // 方式一：toStyledString()（带缩进，适合调试）
            LOG_DEBUG << "JSON: " << root.toStyledString();

            // 方式二：FastWriter（单行紧凑）
            Json::FastWriter writer;
            LOG_INFO << "JSON: " << writer.write(root);

            // 方式三：StreamWriter（推荐，现代写法）
            Json::StreamWriterBuilder builder;
            builder["indentation"] = "";  // 空字符串=单行
            LOG_INFO << "JSON: " << Json::writeString(builder, root);


            // 发送post请求
            Json::Value postRequestBody;
            postRequestBody["username"]           = "emilys";
            postRequestBody["password"]           = "emilyspass";
            postRequestBody["expiresInMins"]      = 30;

            HttpClientUtil::Headers headersPost;
            headersPost["Authorization"] =
                "Bearer xxxxxxxxx";
            headersPost["X-Request-Id"] =
                "123456";
            headersPost["Content-Type"] =
               "application/json";

            // 1. 发送 JSON 请求
            /*auto resultPost = co_await HttpClientUtil::PostJson(
            "https://api.example.com/user/login",
            body);*/

            // 2. 携带 Header
            /*auto resultPost =
            co_await HttpClientUtil::PostJson(
           "https://api.example.com/user/add",
           body,
           headers);*/

            // 自签 HTTPS 证书
            auto resultPost =
            co_await HttpClientUtil::PostJson(
                "https://dummyjson.com/auth/login",
                postRequestBody,
                headersPost, //不传就指定：{},
                false,     // validateCert
                10);       // timeout

            /*if (!result.success())
            {
                LOG_ERROR << "request failed: "
                          << result.error;
                co_return;
            }
            LOG_INFO << "response code="
                     << result.code;
            LOG_INFO << "response body="
                     << result.body;*/
            if (!result.success())
            {
                throw ::HttpException(
                    result.error);
            }

            /*auto json =
                result.json();

            int code =
                json["code"].asInt();

            std::string msg =
                json["msg"].asString();

            int userId =
                json["data"]["userId"].asInt();

            LOG_INFO
                << "code=" << code
                << ", msg=" << msg
                << ", userId=" << userId;*/
            auto jsonRespPost = resultPost.jsonBody;
            if (jsonRespPost)
            {
                LOG_DEBUG << "Response:\n" << jsonRespPost->toStyledString();

                std::string token     = (*jsonRespPost)["accessToken"].asString();
                std::string firstName = (*jsonRespPost)["firstName"].asString();
                std::string email     = (*jsonRespPost)["email"].asString();

                LOG_INFO << "Login success!";
                LOG_INFO << "firstName=" << firstName;
                LOG_INFO << "email="     << email;
                LOG_INFO << "token="     << token.substr(0, 20) << "..."; // 只打印前20位
            }


            // findByPrimaryKey：找不到时抛 UnexpectedRows 异常
            // ✅ 推荐：与数据库主键类型一致
            //int64_t id = req->getParameter("id");  // 或用 long long
            const auto user = co_await mapper.findByPrimaryKey(static_cast<int64_t>(id));

            // mapper 查询到的 user 对象
            // ✅ 转为 JSON 打印（Drogon Model 自带 toJson()）
            LOG_DEBUG << "User: " << user.toJson().toStyledString();
            // 单行紧凑打印
            //Json::FastWriter writer;
            LOG_INFO << "User: " << writer.write(user.toJson());

            callback(common::success(user.toJson()));


        }
        catch (const UnexpectedRows &)
        {
            // 专门捕获"未找到行"的异常
            callback(common::fail(common::ERR_NOT_FOUND, "用户不存在",
                               HttpStatusCode::k404NotFound));
        }
        catch (const DrogonDbException &e)
        {
            LOG_ERROR << "ORM getUserById error: " << e.base().what();
            callback(common::fail(common::ERR_DB, "数据库错误",
                               HttpStatusCode::k500InternalServerError));
        }
    }

    drogon::Task<std::string> UserControllerDbClient::getRoomStatus(const int roomId)
        {
        const auto redis = drogon::app().getRedisClient("default");

            LOG_INFO << "roomId=" << roomId;

            const auto result =
                co_await redis->execCommandCoro(
                    "GET cpp:live:%d",
                    roomId);

            LOG_INFO << "type=" << static_cast<int>(result.type());
            LOG_INFO << "isNil=" << result.isNil();

            if(!result.isNil())
            {
                co_return result.asString();
            }

            co_return "无法读取到值";
        }

drogon::Task<void> UserControllerDbClient::testRedis()
    {
        const auto redis =
            drogon::app().getRedisClient();

        const auto setResult =
            co_await redis->execCommandCoro(
                "SET test_key hello");

        const auto getResult =
            co_await redis->execCommandCoro(
                "GET test_key");

        LOG_INFO
            << "nil="
            << getResult.isNil();

        if(!getResult.isNil())
        {
            LOG_INFO
                << getResult.asString();
        }

        co_return;
    }
