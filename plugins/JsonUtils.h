#pragma once

#include <json/json.h>
#include <memory>
#include <sstream>
#include <string>
#include <trantor/utils/Logger.h>

// ─────────────────────────────────────
// 工具函数：string → shared_ptr<Json::Value>
// ─────────────────────────────────────
inline std::shared_ptr<Json::Value> parseJsonStr(const std::string &jsonStr)
{
    if (jsonStr.empty())
    {
        LOG_WARN << "JSON string is empty";
        return nullptr;
    }

    auto root = std::make_shared<Json::Value>();
    Json::CharReaderBuilder builder;
    std::string errs;

    std::istringstream iss(jsonStr);
    bool ok = Json::parseFromStream(builder, iss, root.get(), &errs);

    if (!ok)
    {
        LOG_ERROR << "JSON parse failed: " << errs;
        return nullptr;
    }

    return root;
}

// ─────────────────────────────────────
// 安全取值工具（有默认值，不会抛异常）
// ─────────────────────────────────────
template<typename T>
T safeGet(const Json::Value &json,
          const std::string &key,
          const T           &defaultVal)
{
    if (!json.isMember(key) || json[key].isNull())
        return defaultVal;

    if constexpr (std::is_same_v<T, std::string>)
        return json[key].asString();
    else if constexpr (std::is_same_v<T, int>)
        return json[key].asInt();
    else if constexpr (std::is_same_v<T, int64_t>)
        return json[key].asInt64();
    else if constexpr (std::is_same_v<T, double>)
        return json[key].asDouble();
    else if constexpr (std::is_same_v<T, bool>)
        return json[key].asBool();
    else
        return defaultVal;
}

// ─────────────────────────────────────
// 实际业务使用
// ─────────────────────────────────────
inline void processResponse(const std::string &rawJson)
{
    // 1. 解析
    auto jsonPtr = parseJsonStr(rawJson);

    // 2. 判断有值才处理
    if (!jsonPtr)
    {
        LOG_ERROR << "Invalid JSON, skip processing";
        return;
    }

    const Json::Value &json = *jsonPtr;

    // 3. 判断字段存在再取值
    // isMember()    → 判断 key 是否存在
    // !isNull()     → 判断值不为 null
    // isString()    → 判断值类型

    // ✅ 方式一：isMember + 类型判断（最严谨）
    if (json.isMember("name") && json["name"].isString())
    {
        std::string name = json["name"].asString();
        LOG_INFO << "name=" << name;
    }

    // ✅ 方式二：safeGet 带默认值（最简洁）
    std::string email  = safeGet<std::string>(json, "email",  "");
    int         age    = safeGet<int>        (json, "age",    0);
    bool        active = safeGet<bool>       (json, "active", false);


    const Json::Value &j = *jsonPtr;

    /*
    j.isMember("key")       // key 是否存在
    j["key"].isNull()       // 值是否为 null
    j["key"].isString()     // 是否字符串
    j["key"].isInt()        // 是否整数
    j["key"].isDouble()     // 是否浮点
    j["key"].isBool()       // 是否布尔
    j["key"].isArray()      // 是否数组
    j["key"].isObject()     // 是否对象
    j["key"].empty()        // 数组/对象是否为空
    j["key"].size()         // 数组/对象长度

    // 取值带默认（key 不存在时不抛异常）
    j.get("key", "默认值").asString()
    j.get("key", 0).asInt()
    j.get("key", false).asBool()
    */

    LOG_INFO << "email="  << email;
    LOG_INFO << "age="    << age;
    LOG_INFO << "active=" << active;

    // ✅ 方式三：get() 带默认值（jsoncpp 内置）
    std::string city = json.get("city", "unknown").asString();
    LOG_INFO << "city=" << city;

    // ✅ 嵌套对象取值
    if (json.isMember("address") && json["address"].isObject())
    {
        const Json::Value &addr = json["address"];
        std::string street = addr.get("street", "").asString();
        std::string zip    = addr.get("zipcode", "").asString();
        LOG_INFO << "street=" << street << " zip=" << zip;
    }

    // ✅ 数组取值
    if (json.isMember("tags") && json["tags"].isArray())
    {
        for (const auto &tag : json["tags"])
        {
            LOG_INFO << "tag=" << tag.asString();
        }
    }
}