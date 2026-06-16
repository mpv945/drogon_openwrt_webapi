#pragma once
#include <drogon/drogon.h>
#include <json/json.h>
#include <string>

/**
 * 统一 API 响应格式
 * {
 *   "code":    0,        // 0=成功, 非0=业务错误
 *   "message": "ok",
 *   "data":    { ... }   // 可选
 * }
 */
/*namespace common {

    inline drogon::HttpResponsePtr success(const Json::Value &data = Json::nullValue,
                                           const std::string &msg = "ok")
    {
        Json::Value resp;
        resp["code"]    = 0;
        resp["message"] = msg;
        if (!data.isNull())
            resp["data"] = data;

        auto response = drogon::HttpResponse::newHttpJsonResponse(resp);
        response->setStatusCode(drogon::k200OK);
        // ✅ 显式指定 utf-8 编码
        response->setContentTypeCodeAndCustomString(
            drogon::CT_APPLICATION_JSON,
            "application/json; charset=utf-8");
        return response;
    }

    inline drogon::HttpResponsePtr fail(int code,
                                        const std::string &msg,
                                        drogon::HttpStatusCode httpCode = drogon::k400BadRequest)
    {
        Json::Value resp;
        resp["code"]    = code;
        resp["message"] = msg;

        auto response = drogon::HttpResponse::newHttpJsonResponse(resp);
        response->setStatusCode(httpCode);
        // ✅ 同样加上
        response->setContentTypeCodeAndCustomString(
            drogon::CT_APPLICATION_JSON,
            "application/json; charset=utf-8");
        return response;
    }

    // 常用错误码
    constexpr int ERR_PARAM        = 1001;  // 参数错误
    constexpr int ERR_NOT_FOUND    = 1002;  // 记录不存在
    constexpr int ERR_DB           = 1003;  // 数据库错误
    constexpr int ERR_DUPLICATE    = 1004;  // 唯一键冲突
    constexpr int ERR_INTERNAL     = 9999;  // 内部错误

} // namespace api*/

#include <json/json.h>
#include <drogon/drogon.h>
#include <string>
#include <sstream>
#include <iomanip>

namespace common {

// 把 \uXXXX 转义还原为 UTF-8 字节
inline std::string unescapeUnicode(const std::string &s)
{
    std::string result;
    result.reserve(s.size());

    for (size_t i = 0; i < s.size(); )
    {
        // 匹配 \uXXXX
        if (i + 5 < s.size()
            && s[i] == '\\'
            && s[i+1] == 'u'
            && isxdigit(s[i+2]) && isxdigit(s[i+3])
            && isxdigit(s[i+4]) && isxdigit(s[i+5]))
        {
            // 解析码点
            uint32_t cp = std::stoul(s.substr(i + 2, 4), nullptr, 16);

            // 检查是否是代理对 \uD800\uDC00（emoji等）
            if (cp >= 0xD800 && cp <= 0xDBFF && i + 11 < s.size()
                && s[i+6] == '\\' && s[i+7] == 'u'
                && isxdigit(s[i+8]) && isxdigit(s[i+9])
                && isxdigit(s[i+10]) && isxdigit(s[i+11]))
            {
                uint32_t low = std::stoul(s.substr(i + 8, 4), nullptr, 16);
                cp = 0x10000 + ((cp - 0xD800) << 10) + (low - 0xDC00);
                i += 12;
            }
            else
            {
                i += 6;
            }

            // 码点编码为 UTF-8
            if (cp <= 0x7F)
            {
                result += static_cast<char>(cp);
            }
            else if (cp <= 0x7FF)
            {
                result += static_cast<char>(0xC0 | (cp >> 6));
                result += static_cast<char>(0x80 | (cp & 0x3F));
            }
            else if (cp <= 0xFFFF)
            {
                result += static_cast<char>(0xE0 | (cp >> 12));
                result += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                result += static_cast<char>(0x80 | (cp & 0x3F));
            }
            else
            {
                result += static_cast<char>(0xF0 | (cp >> 18));
                result += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
                result += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                result += static_cast<char>(0x80 | (cp & 0x3F));
            }
        }
        else
        {
            result += s[i++];
        }
    }
    return result;
}

inline std::string toJsonString(const Json::Value &val)
{
    Json::StreamWriterBuilder builder;
    builder["emitUTF8"]     = true;
    builder["indentation"]  = "";
    builder["commentStyle"] = "None";
    std::string raw = Json::writeString(builder, val);

    // emitUTF8 不生效时兜底：手动还原转义
    return unescapeUnicode(raw);
}

inline drogon::HttpResponsePtr success(const Json::Value &data = Json::nullValue,
                                       const std::string &msg  = "ok")
{
    Json::Value resp;
    resp["code"]    = 0;
    resp["message"] = msg;
    if (!data.isNull())
        resp["data"] = data;

    auto response = drogon::HttpResponse::newHttpResponse();
    response->setStatusCode(drogon::k200OK);
    response->setContentTypeCodeAndCustomString(
        drogon::CT_APPLICATION_JSON,
        "application/json; charset=utf-8");
    response->setBody(toJsonString(resp));
    return response;
}

inline drogon::HttpResponsePtr fail(int code,
                                    const std::string &msg,
                                    drogon::HttpStatusCode httpCode = drogon::k400BadRequest)
{
    Json::Value resp;
    resp["code"]    = code;
    resp["message"] = msg;

    auto response = drogon::HttpResponse::newHttpResponse();
    response->setStatusCode(httpCode);
    response->setContentTypeCodeAndCustomString(
        drogon::CT_APPLICATION_JSON,
        "application/json; charset=utf-8");
    response->setBody(toJsonString(resp));
    return response;
}

    // 常用错误码
    constexpr int ERR_PARAM        = 1001;  // 参数错误
    constexpr int ERR_NOT_FOUND    = 1002;  // 记录不存在
    constexpr int ERR_DB           = 1003;  // 数据库错误
    constexpr int ERR_DUPLICATE    = 1004;  // 唯一键冲突
    constexpr int ERR_INTERNAL     = 9999;  // 内部错误
} // namespace common
