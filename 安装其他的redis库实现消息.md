是的，Linux 完全支持 `redis-plus-plus`，而且生产环境非常常见。

不过我不建议你像网上很多教程那样：

```bash
git clone hiredis
make install

git clone redis-plus-plus
make install
```

因为后期升级、迁移服务器、Docker构建都会比较麻烦。

---

# 生产环境推荐方案

按优先级排序：

| 方案     | 开发环境                | 生产环境  | 推荐度   |
| ------ | ------------------- | ----- | ----- |
| vcpkg  | Windows/Linux/macOS | Linux | ⭐⭐⭐⭐⭐ |
| Conan  | Windows/Linux/macOS | Linux | ⭐⭐⭐⭐⭐ |
| 源码安装   | Linux               | Linux | ⭐⭐    |
| 系统包管理器 | Linux               | Linux | ⭐     |

---

# 方案1：vcpkg（最适合 Drogon）

如果你的项目本身已经用 CMake：

## 安装

```bash
git clone https://github.com/microsoft/vcpkg.git

cd vcpkg

./bootstrap-vcpkg.sh
```

---

## 安装 redis++

```bash
./vcpkg install redis-plus-plus
```

自动安装：

```text
redis-plus-plus
    ↓
hiredis
```

---

## 安装 Drogon

```bash
./vcpkg install drogon
```

---

## CMake

```cmake
find_package(Drogon CONFIG REQUIRED)
find_package(redis++ CONFIG REQUIRED)

target_link_libraries(
    myserver
    PRIVATE
    Drogon::Drogon
    redis++::redis++
)
```

---

# 方案2：Conan（大型项目推荐）

安装：

```bash
pip install conan
```

---

conanfile.txt

```ini
[requires]
drogon/1.9.10
redis-plus-plus/1.3.12

[generators]
CMakeDeps
CMakeToolchain
```

安装：

```bash
conan install . --build=missing
```

---

# 方案3：源码安装（简单直接）

适合：

```text
CentOS 7
Ubuntu
银河麒麟
统信UOS
```

---

## 安装 hiredis

```bash
git clone https://github.com/redis/hiredis.git

cd hiredis

make -j

sudo make install

sudo ldconfig
```

---

## 安装 redis++

```bash
git clone https://github.com/sewenew/redis-plus-plus.git

cd redis-plus-plus

mkdir build

cd build

cmake ..

make -j

sudo make install

sudo ldconfig
```

---

## 验证

```bash
ldconfig -p | grep redis++
```

应该看到：

```text
libredis++.so
```

---

# CentOS7 特别注意

CentOS7 默认：

```text
gcc 4.8
```

太老了。

redis-plus-plus 要求：

```text
C++17
```

建议：

```bash
yum install centos-release-scl

yum install devtoolset-11

scl enable devtoolset-11 bash
```

验证：

```bash
g++ --version
```

至少：

```text
g++ 10+
```

---

# Ubuntu

最简单：

```bash
apt install build-essential cmake

git clone ...
```

即可。

---

# Docker生产环境（推荐）

我更推荐：

```text
Redis
Drogon
redis++
```

全部放 Docker。

---

Dockerfile

```dockerfile
FROM ubuntu:24.04

RUN apt update && \
    apt install -y \
    git \
    cmake \
    g++ \
    make

# hiredis
RUN git clone https://github.com/redis/hiredis.git && \
    cd hiredis && \
    make && \
    make install

# redis++
RUN git clone https://github.com/sewenew/redis-plus-plus.git && \
    cd redis-plus-plus && \
    mkdir build && \
    cd build && \
    cmake .. && \
    make && \
    make install
```

这样：

```text
开发环境
测试环境
生产环境
```

完全一致。

---

# 结合你的直播/VOD项目

我建议：

```text
Drogon
    ↓
HTTP API

Drogon RedisClient
    ↓
CRUD
缓存
计数器
TTL

redis-plus-plus
    ↓
Pub/Sub

MySQL
    ↓
业务数据
```

即：

```text
Redis CRUD
    → Drogon自带

Redis Publish
    → redis++

Redis Subscribe
    → redis++
```

这是目前最稳妥的组合。

另外提醒一点：如果你后面要做

```text
录制任务
转码任务
直播状态同步
```

建议：

* Pub/Sub 用于实时通知
* Redis Streams 用于可靠任务队列

因为 Pub/Sub 的消息在订阅者离线时会直接丢失，而 Streams 可以消费确认和重放。这样更适合生产级直播系统。






如果你的目标是：

```text
开发环境：
    Windows
    macOS

生产环境：
    Linux(CentOS/Ubuntu/Kylin)

框架：
    Drogon + redis-plus-plus
```

建议不要手工安装 hiredis 和 redis-plus-plus，而是统一使用 **vcpkg**（Windows/macOS/Linux 都支持）。

这样三个平台的 CMake 配置完全一致。

---

# 方案一：推荐使用 vcpkg

## Windows

安装 vcpkg：

```powershell
git clone https://github.com/microsoft/vcpkg.git

cd vcpkg

.\bootstrap-vcpkg.bat
```

安装依赖：

```powershell
.\vcpkg install redis-plus-plus:x64-windows
.\vcpkg install drogon:x64-windows
```

---

## macOS

安装 vcpkg：

```bash
git clone https://github.com/microsoft/vcpkg.git

cd vcpkg

./bootstrap-vcpkg.sh
```

安装：

```bash
./vcpkg install redis-plus-plus
./vcpkg install drogon
```

---

# 方案二：macOS Homebrew

如果只装 Redis 客户端库：

```bash
brew install hiredis
```

然后：

```bash
git clone https://github.com/sewenew/redis-plus-plus.git

mkdir build
cd build

cmake ..
make -j8

sudo make install
```

不过不如 vcpkg 方便。

---

# Windows Redis 服务

Redis 官方没有原生 Windows Server 版本。

开发环境推荐：

## 方式1：Docker

安装：

[Docker Desktop](https://www.docker.com/products/docker-desktop/?utm_source=chatgpt.com)

启动 Redis：

```powershell
docker run -d ^
  --name redis ^
  -p 6379:6379 ^
  redis:7
```

带密码：

```powershell
docker run -d ^
  --name redis ^
  -p 6379:6379 ^
  redis:7 ^
  redis-server --requirepass 123456
```

---

## 方式2：WSL2

安装 Ubuntu：

```powershell
wsl --install
```

然后：

```bash
sudo apt install redis-server
```

这种方式也很好。

---

# macOS Redis

直接：

```bash
brew install redis

brew services start redis
```

密码配置：

编辑：

```bash
/usr/local/etc/redis.conf
```

或：

```bash
/opt/homebrew/etc/redis.conf
```

增加：

```conf
requirepass 123456
```

重启：

```bash
brew services restart redis
```

---

# 跨平台 CMake

推荐：

```cmake
cmake_minimum_required(VERSION 3.20)

project(MyServer)

find_package(Drogon CONFIG REQUIRED)
find_package(redis++ CONFIG REQUIRED)

add_executable(MyServer
    main.cc
)

target_link_libraries(
    MyServer
    PRIVATE
    Drogon::Drogon
    redis++::redis++
)
```

---

# Redis 密码连接

三个平台代码完全一样：

```cpp
#include <sw/redis++/redis++.h>

sw::redis::ConnectionOptions opts;

opts.host = "127.0.0.1";
opts.port = 6379;

opts.password = "123456";

opts.db = 0;

auto redis =
    std::make_shared<sw::redis::Redis>(opts);
```

---

# Windows/macOS/Linux统一封装

建议做单例：

```cpp
class RedisManager
{
public:

    static RedisManager& instance();

    sw::redis::Redis& redis();

private:

    RedisManager();

    std::unique_ptr<sw::redis::Redis> redis_;
};
```

业务代码：

```cpp
RedisManager::instance()
    .redis()
    .publish(
        "live:event",
        payload);
```

这样：

```text
Windows开发
macOS开发
Linux部署
```

代码完全一致。

---

# 对于 Drogon 项目更推荐

目录：

```text
project
├── controllers
├── services
├── redis
│   ├── RedisManager.h
│   ├── RedisManager.cpp
│   ├── RedisPublisher.h
│   ├── RedisPublisher.cpp
│   ├── RedisSubscriber.h
│   ├── RedisSubscriber.cpp
│   └── EventBus.h
├── models
├── config.json
└── main.cc
```

其中：

* Drogon RedisClient：CRUD、缓存、TTL
* redis-plus-plus：Pub/Sub
* EventBus：事件分发
* Controller：只负责发布事件

这是比较适合你当前直播/VOD架构的跨平台实现方式。




对于 Drogon 项目，我建议采用：

```text
Drogon 自带 RedisClient
    ↓
负责 CRUD、缓存、计数器

redis-plus-plus
    ↓
负责 Pub/Sub
```

这是目前最稳定的方案。

因为 Drogon 的 RedisClient 本质是请求/响应模式，不适合长期 SUBSCRIBE 连接。Redis Pub/Sub 是持续消息流，更适合 redis-plus-plus。([Redis][1])

---

# 一、安装依赖

## CentOS 7

### 1. 安装 hiredis

```bash
git clone https://github.com/redis/hiredis.git

cd hiredis

make

sudo make install

sudo ldconfig
```

hiredis 是 redis-plus-plus 的底层依赖。([Redis][2])

---

### 2. 安装 redis-plus-plus

```bash
git clone https://github.com/sewenew/redis-plus-plus.git

cd redis-plus-plus

mkdir build

cd build

cmake ..

make -j4

sudo make install

sudo ldconfig
```

redis-plus-plus 依赖 hiredis。([redisio.com][3])

---

### 3. 验证

```bash
ls /usr/local/include/sw/redis++
```

应该看到：

```text
redis++.h
subscriber.h
...
```

---

# 二、CMake 配置

假设 Drogon 工程：

```text
project/
 ├── CMakeLists.txt
 ├── controllers/
 ├── services/
 └── redis/
```

增加：

```cmake
find_package(Drogon REQUIRED)

find_package(redis++ REQUIRED)

add_executable(${PROJECT_NAME}
    main.cc
)

target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE
    Drogon::Drogon
    redis++::redis++
)
```

如果系统找不到：

```cmake
include_directories(
    /usr/local/include
)

link_directories(
    /usr/local/lib
)

target_link_libraries(
    ${PROJECT_NAME}
    redis++
    hiredis
)
```

---

# 三、统一配置

建议：

```cpp
// RedisConfig.h
#pragma once

namespace RedisConfig
{
    constexpr auto HOST = "127.0.0.1";
    constexpr int PORT = 6379;

    constexpr auto PASSWORD = "123456";

    constexpr int DB = 0;
}
```

---

# 四、Redis Publish 工具类

## RedisPub.h

```cpp
#pragma once

#include <sw/redis++/redis++.h>

class RedisPub
{
public:

    static RedisPub& instance();

    void publish(
        const std::string& channel,
        const std::string& message);

private:

    RedisPub();

    std::shared_ptr<sw::redis::Redis> redis_;
};
```

---

## RedisPub.cpp

密码连接：

```cpp
#include "RedisPub.h"
#include "RedisConfig.h"

using namespace sw::redis;

RedisPub::RedisPub()
{
    ConnectionOptions opts;

    opts.host = RedisConfig::HOST;

    opts.port = RedisConfig::PORT;

    opts.password = RedisConfig::PASSWORD;

    opts.db = RedisConfig::DB;

    redis_ =
        std::make_shared<Redis>(opts);
}
```

Redis 支持密码认证和 ACL 用户认证。([redis-stack.io][4])

---

发布：

```cpp
RedisPub&
RedisPub::instance()
{
    static RedisPub obj;

    return obj;
}

void RedisPub::publish(
    const std::string& channel,
    const std::string& message)
{
    redis_->publish(
        channel,
        message);
}
```

---

# 五、控制器调用

任何 Controller：

```cpp
#include "RedisPub.h"

RedisPub::instance().publish(
    "live:event",
    R"({
        "cmd":"live_start",
        "roomId":1001
    })");
```

---

# 六、Redis Subscriber

## RedisSubscriber.h

```cpp
#pragma once

#include <sw/redis++/redis++.h>

class RedisSubscriber
{
public:

    static RedisSubscriber& instance();

    void start();

private:

    RedisSubscriber();

    void run();

    std::shared_ptr<sw::redis::Redis> redis_;
};
```

---

## RedisSubscriber.cpp

### 初始化

```cpp
#include "RedisSubscriber.h"

using namespace sw::redis;

RedisSubscriber::RedisSubscriber()
{
    ConnectionOptions opts;

    opts.host = "127.0.0.1";

    opts.port = 6379;

    opts.password = "123456";

    opts.db = 0;

    redis_ =
        std::make_shared<Redis>(opts);
}
```

---

### 启动监听

```cpp
RedisSubscriber&
RedisSubscriber::instance()
{
    static RedisSubscriber obj;

    return obj;
}

void RedisSubscriber::start()
{
    std::thread(
        [this]
        {
            run();
        })
        .detach();
}
```

---

### 订阅

```cpp
void RedisSubscriber::run()
{
    auto sub =
        redis_->subscriber();

    sub.on_message(
        [this](
            std::string channel,
            std::string msg)
        {
            LOG_INFO
                << "channel="
                << channel
                << " msg="
                << msg;

            handleMessage(
                channel,
                msg);
        });

    sub.subscribe(
        "live:event");

    while (true)
    {
        try
        {
            sub.consume();
        }
        catch (const std::exception &e)
        {
            LOG_ERROR
                << e.what();

            std::this_thread::sleep_for(
                std::chrono::seconds(1));
        }
    }
}
```

redis-plus-plus 的订阅模式需要持续调用 `consume()` 获取消息。([Stack Overflow][5])

---

# 七、业务处理

## EventBus（推荐）

```cpp
class EventBus
{
public:

    using Callback =
        std::function<void(
            const std::string&)>;

    static EventBus& instance();

    void subscribe(
        const std::string& topic,
        Callback cb);

    void publish(
        const std::string& topic,
        const std::string& msg);

private:

    std::unordered_map<
        std::string,
        std::vector<Callback>>
        handlers_;
};
```

---

收到 Redis 消息：

```cpp
void handleMessage(
    const std::string& channel,
    const std::string& msg)
{
    EventBus::instance()
        .publish(
            channel,
            msg);
}
```

---

业务模块：

```cpp
EventBus::instance()
    .subscribe(
        "live:event",
        [](const std::string& msg)
        {
            LOG_INFO
                << "直播事件:"
                << msg;
        });
```

---

# 八、main()启动

```cpp
int main()
{
    RedisSubscriber::instance()
        .start();

    drogon::app()
        .loadConfigFile(
            "config.json");

    drogon::app().run();
}
```

---

# 九、Redis 密码配置

如果 Redis 配置：

```conf
requirepass 123456
```

则：

```cpp
opts.password = "123456";
```

即可认证。Redis 6+ ACL 模式还支持：

```text
AUTH username password
```

形式。([redis-stack.io][4])

---

对于你目前的直播/VOD项目，我建议最终目录结构：

```text
src/
 ├── controller/
 ├── service/
 ├── redis/
 │    ├── RedisPub.h
 │    ├── RedisPub.cpp
 │    ├── RedisSubscriber.h
 │    ├── RedisSubscriber.cpp
 │    ├── EventBus.h
 │    └── EventBus.cpp
 └── main.cc
```

这样：

* Drogon RedisClient → CRUD、缓存、TTL、计数器
* redis-plus-plus → Pub/Sub
* EventBus → 分发业务事件
* Controller → 只负责发布消息

后面即使切换到 Redis Streams、Kafka、RabbitMQ，业务层代码也基本不用改。

[1]: https://redis.io/docs/latest/develop/pubsub/?utm_source=chatgpt.com "Redis Pub/sub | Docs"
[2]: https://redis.io/docs/latest/develop/clients/hiredis/?utm_source=chatgpt.com "hiredis guide (C) | Docs"
[3]: https://www.redisio.com/en/redis-plus-plus.html?utm_source=chatgpt.com "sewenew/redis-plus-plus - Redis 中文文档"
[4]: https://redis-stack.io/commands/auth/?utm_source=chatgpt.com "AUTH | Redis"
[5]: https://stackoverflow.com/questions/79433414/redis-plus-plus-subscriber-issue-hiredis?utm_source=chatgpt.com "Redis plus plus subscriber issue ( hiredis ) - Stack Overflow"




## 问题分析

这个警告来自 hiredis 自身的 CMake 配置文件大小写不一致，是 **hiredis 包本身的 bug**，不是你代码的问题。在 vcpkg 环境下有几种处理方式：

---

## 解决方案

### 方案一：忽略警告（最简单，推荐）

这个警告是 **dev warning**，不影响编译和运行。在 CMakeLists.txt 顶部添加：

```cmake
cmake_minimum_required(VERSION 3.x)
project(YourProject)

# 抑制 dev 警告
set(CMAKE_WARN_DEPRECATED OFF CACHE BOOL "" FORCE)
```

或者在 CLion 的 CMake 选项中添加启动参数：

```
Settings → Build, Execution, Deployment → CMake → CMake options:
-Wno-dev
```

---

### 方案二：不显式 find hiredis，让 redis++ 自动带入（推荐）

redis++ 依赖 hiredis，vcpkg 会自动处理依赖，不需要手动 `find_package(hiredis)`：

```cmake
cmake_minimum_required(VERSION 3.15)
project(YourProject)

find_package(Drogon CONFIG REQUIRED)
find_package(redis++ CONFIG REQUIRED)
# ❌ 删掉这行 → find_package(hiredis CONFIG REQUIRED)

add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE
    Drogon::Drogon
    redis++::redis++
    # ❌ 删掉这行 → hiredis::hiredis（redis++ 会自动链接）
)
```

---

### 方案三：改用大写 Hiredis（规避大小写冲突）

```cmake
find_package(redis++ CONFIG REQUIRED)
find_package(Hiredis CONFIG REQUIRED)   # 大写 H

target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE
    Drogon::Drogon
    redis++::redis++
    hiredis::hiredis
)
```

---

### 方案四：vcpkg 工具链确认（排查根本原因）

确认 CLion 已正确配置 vcpkg 工具链，否则会找到系统版本的 hiredis 而非 vcpkg 版：

```
Settings → Build, Execution, Deployment → CMake → CMake options:
-DCMAKE_TOOLCHAIN_FILE=D:/vcpkg/scripts/buildsystems/vcpkg.cmake
```

或在 `CMakeLists.txt` 顶部（project() 之前）加：

```cmake
# 必须在 project() 之前设置
set(CMAKE_TOOLCHAIN_FILE "D:/vcpkg/scripts/buildsystems/vcpkg.cmake"
    CACHE STRING "Vcpkg toolchain file")
```

---

## 推荐组合方案

```cmake
cmake_minimum_required(VERSION 3.15)

# vcpkg 工具链（按实际路径修改）
set(CMAKE_TOOLCHAIN_FILE "D:/vcpkg/scripts/buildsystems/vcpkg.cmake"
    CACHE STRING "Vcpkg toolchain file")

project(YourProject)

find_package(Drogon CONFIG REQUIRED)
find_package(redis++ CONFIG REQUIRED)
# hiredis 由 redis++ 自动携带，无需单独 find_package

add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE
    Drogon::Drogon
    redis++::redis++
)
```

> **结论**：这个警告是 hiredis 上游包的问题，**方案二**（删掉多余的 `find_package(hiredis)` 和 `hiredis::hiredis`）是最干净的解法，因为 redis++ 已经传递依赖了 hiredis，无需重复声明。

