#pragma once
#include <drogon/drogon.h>
#include "../common/ApiResponse.h"

using namespace drogon;

class UserControllerDbClient
    : public drogon::HttpController<UserControllerDbClient>
{
public:
    METHOD_LIST_BEGIN
        /*ADD_METHOD_TO(UserControllerDbClient::createUser,  "/api/v1/users",      Post);
        ADD_METHOD_TO(UserControllerDbClient::listUsers,   "/api/v1/users",      Get);*/
        ADD_METHOD_TO(UserControllerDbClient::getUserById, "/api/v1/users/{id}", Get);
        ADD_METHOD_TO(UserControllerDbClient::getUserOrmById, "/api/v2/users/{id}", Get);
        /*ADD_METHOD_TO(UserControllerDbClient::updateUser,  "/api/v1/users/{id}", Put);
        ADD_METHOD_TO(UserControllerDbClient::deleteUser,  "/api/v1/users/{id}", Delete);*/
    METHOD_LIST_END

    // 只写函数签名
    /*drogon::Task<> createUser(drogon::HttpRequestPtr req,
                               std::function<void(const drogon::HttpResponsePtr &)> callback);

    drogon::Task<> listUsers(drogon::HttpRequestPtr req,
                              std::function<void(const drogon::HttpResponsePtr &)> callback);*/

    static Task<> getUserById(HttpRequestPtr req,
                                      std::function<void(const HttpResponsePtr &)> callback,
                                      uint64_t id);
    static Task<> getUserOrmById(HttpRequestPtr req,
                       std::function<void(const HttpResponsePtr &)> callback,
                       uint64_t id);

    static drogon::Task<std::string> getRoomStatus(int roomId);

    static drogon::Task<void> testRedis();

    /*drogon::Task<> updateUser(drogon::HttpRequestPtr req,
                               std::function<void(const drogon::HttpResponsePtr &)> callback,
                               uint64_t id);

    drogon::Task<> deleteUser(drogon::HttpRequestPtr req,
                               std::function<void(const drogon::HttpResponsePtr &)> callback,
                               uint64_t id);*/

};