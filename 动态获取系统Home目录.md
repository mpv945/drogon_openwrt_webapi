要跨 **Windows / macOS / Linux** 自动适配“用户目录”，核心就是：不要手写路径，而是用系统环境变量 + 标准库兜底。

---

# ✅ 推荐做法（生产级）

## ✔ 方案1：优先用 C++17 filesystem + HOME / USERPROFILE

```cpp id="k9m2aa"
#include <cstdlib>
#include <filesystem>

std::filesystem::path getUserHome()
{
#if defined(_WIN32)
    const char* home = std::getenv("USERPROFILE");
#else
    const char* home = std::getenv("HOME");
#endif

    if (home)
        return std::filesystem::path(home);

    return std::filesystem::current_path(); // 兜底
}
```

---

## ✔ 使用方式

```cpp id="p8q2bb"
auto configPath =
    getUserHome() / "drogon_openwrt_webapi" / "config.json";

drogon::app().loadConfigFile(configPath.string());
```

---

# 🧠 各平台对应关系

| 系统      | 用户目录变量      |
| ------- | ----------- |
| Windows | USERPROFILE |
| Linux   | HOME        |
| macOS   | HOME        |

---

# 🚀 方案2（更专业）：统一封装工具类 ⭐⭐⭐⭐⭐

## EnvUtil.h

```cpp id="t9k1dd"
#pragma once
#include <filesystem>

class EnvUtil
{
public:
    static std::filesystem::path userHome();
};
```

---

## EnvUtil.cpp

```cpp id="m7p2cc"
#include "EnvUtil.h"
#include <cstdlib>

std::filesystem::path EnvUtil::userHome()
{
#if defined(_WIN32)
    if (const char* home = std::getenv("USERPROFILE"))
        return home;
#else
    if (const char* home = std::getenv("HOME"))
        return home;
#endif

    return std::filesystem::current_path();
}
```

---

## 使用

```cpp id="v8m2ee"
auto path =
    EnvUtil::userHome()
    / "drogon_openwrt_webapi"
    / "config.json";

drogon::app().loadConfigFile(path.string());
```

---

# 🚨 方案3（最稳生产方案）：AppData / XDG 规范

如果你做的是“服务级应用”，建议用标准路径：

---

## Windows

```
C:\Users\xxx\AppData\Roaming\your_app\
```

---

## Linux

```
~/.config/your_app/
```

---

## macOS

```
~/Library/Application Support/your_app/
```

---

## 统一写法

```cpp id="k3m8ff"
std::filesystem::path getAppConfigDir()
{
#if defined(_WIN32)
    return std::getenv("APPDATA");
#elif defined(__APPLE__)
    return EnvUtil::userHome() / "Library/Application Support";
#else
    const char* xdg = std::getenv("XDG_CONFIG_HOME");
    if (xdg)
        return xdg;
    return EnvUtil::userHome() / ".config";
#endif
}
```

---

## 使用

```cpp id="q2m9gg"
auto config =
    getAppConfigDir()
    / "drogon_openwrt_webapi"
    / "config.json";
```

---

# 🎯 推荐你当前项目（直播/VOD）用哪个？

## ✔ 开发阶段（推荐）

```cpp
HOME / project / config.json
```

---

## ✔ 生产阶段（推荐）

```cpp
~/.config/drogon_openwrt_webapi/config.json
```

或 Windows：

```cpp
%APPDATA%\drogon_openwrt_webapi\config.json
```

---

# 🚀 最佳实践总结

| 方式                       | 推荐度   | 说明   |
| ------------------------ | ----- | ---- |
| getenv(HOME/USERPROFILE) | ⭐⭐⭐⭐  | 简单可靠 |
| std::filesystem + HOME   | ⭐⭐⭐⭐⭐ | 推荐   |
| XDG / AppData 规范         | ⭐⭐⭐⭐⭐ | 生产级  |
| 写死路径                     | ❌     | 不可用  |

---

# ⚠️ 关键建议（很重要）

你的项目是：

```text
Drogon + Redis + Pub/Sub + VOD/直播
```

👉 一定要做到：

* 配置文件独立
* 不写死路径
* 支持多环境（dev / test / prod）
* Docker 可运行

---

如果你下一步要升级，我可以帮你做一套：

👉 **跨平台配置系统（自动识别 dev/prod + Redis + 日志 + HTTP端口）**

可以直接用于生产部署。
