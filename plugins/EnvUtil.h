#pragma once
#include <filesystem>

class EnvUtil
{
public:
    static std::filesystem::path userHome();

    // static std::string get(
    //     const std::string& key,
    //     const std::string& def = "")
    // {
    //     const char* value =
    //         std::getenv(key.c_str());
    //
    //     if(value == nullptr)
    //     {
    //         return def;
    //     }
    //
    //     return value;
    // }

    static std::string get_safe(
        const std::string& key,
        const std::string& def = "")
    {
        #ifdef _WIN32

                char* value = nullptr;
                size_t len = 0;

                if (_dupenv_s(
                        &value,
                        &len,
                        key.c_str()) == 0 &&
                    value != nullptr)
                {
                    std::string result(value);

                    free(value);

                    return result;
                }

                return def;

        #else

                const char* value =
                    std::getenv(key.c_str());

                return value ? value : def;

        #endif
    }
};