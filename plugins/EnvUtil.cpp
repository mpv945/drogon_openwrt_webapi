#include "EnvUtil.h"
#include <cstdlib>

std::filesystem::path EnvUtil::userHome()
{
    //  auto win_env = get("WORK_DIR");
    #if defined(_WIN32)
        // if (const char* home = std::getenv("USERPROFILE"))
        //     return home;
        //return get("USERPROFILE","");
        const auto win_env = get_safe("USERPROFILE","");

        // std::filesystem::path p(file);
        //
        // if (std::filesystem::exists(p))
        // {
        //     std::cout << "exists\n";
        // }
        return !win_env.empty()?std::filesystem::path(win_env):std::filesystem::current_path();

    #else
        /*if (const char* home = std::getenv("HOME"))
            return home;*/
        //return get_safe("HOME","");
        const auto oth_env = get_safe("HOME","");
        return !oth_env.empty()?std::filesystem::path(oth_env):std::filesystem::current_path();
    #endif

    //return std::filesystem::current_path();
}