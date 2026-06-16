#include <drogon/drogon.h>
#include "../plugins/cors.h"
#include "plugins/RedisConfig.h"
#include "plugins/RedisSubscriber.h"

#include <filesystem>

int main() {

    // 启动时设置日志文件
    //drogon::app().setLogPath("./logs/drogon.log");  // 日志文件
    //drogon::app().setLogLevel(trantor::Logger::kInfo); // 日志级别
    //drogon::app().setLogLevel(trantor::Logger::kDebug); // 日志级别

    LOG_INFO << "Drogon server with file logging";
    // 强制检查当前cpp标准
    std::cout << "检查当前cpp标准" << __cplusplus << std::endl;
    std::unordered_set<int> s{1,2,3};
    if (s.contains(2))
    {
        LOG_INFO << "环境支持cpp20了，修改了CmakeLists.txt";
    }

    registerCors();
    //Set HTTP listener address and port
    drogon::app().addListener("0.0.0.0", 5555);
    //Load config file

    // 平台区分
    /*const auto env = std::getenv("APP_ENV");
    const std::string config =
        env && std::string(env) == "prod"
            ? "config/config-prod.json"
            : "config/config-dev.json";
    drogon::app().loadConfigFile(config);*/

    drogon::app().loadConfigFile("C:/Users/ycwb4646/drogon_openwrt_webapi/config.json");

    // 方案1：当前工作目录（最简单推荐）
    //drogon::app().loadConfigFile("config.json");

    // 跨系统获取家目录
    /*auto path =
    EnvUtil::userHome()
    / "drogon_openwrt_webapi"
    / "config.json";
    drogon::app().loadConfigFile(path.string());*/

    // ✅ 方案2：用户目录（跨机器推荐）
    //std::string path = std::string(getenv("USERPROFILE")) + "\\drogon_openwrt_webapi\\config.json";
    // ✔ Linux/macOS版本
    /*std::string path = std::string(getenv("HOME")) + "/drogon_openwrt_webapi/config.json";
    drogon::app().loadConfigFile(path);
    // ✅ 方案3：程序所在目录（生产推荐 ⭐⭐⭐⭐⭐）
    std::string path = (std::filesystem::current_path() / "config.json").string();
    drogon::app().loadConfigFile(path);
    // 🚀 方案4（最专业）：可执行文件同级目录
    std::filesystem::path exePath = std::filesystem::current_path();
    std::string configPath =(exePath / "config.json").string();
    drogon::app().loadConfigFile(configPath);*/
    // 1️⃣ 反斜杠问题 建议统一： "/" 或 std::filesystem

    //drogon::app().loadConfigFile("C:/Users/ycwb4646/drogon_openwrt_webapi/config.yaml");
    //Run HTTP framework,the method will block in the internal event loop

    // 用通配符路径覆盖全部请求
    /*drogon::app().registerHandler("/{path}",
    [](const drogon::HttpRequestPtr &req,
            std::function<void(const drogon::HttpResponsePtr &)> &&callback)
            {
            const auto resp = drogon::HttpResponse::newHttpResponse();
            resp->setBody("hello");
            callback(resp);
            },
        {drogon::Get, drogon::Post}, {"LoginFilter"});*/


    RedisConfig::load();
    // 启动 Redis 订阅 (不支持订阅和pub）
    // RedisSubscriber::start();
    RedisSubscriber::instance().start();

    // main.cpp 或 config.json 中设置最低输出级别
    //drogon::app().setLogLevel(trantor::Logger::kDebug);

    drogon::app().run();
    return 0;
}
