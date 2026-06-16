cmake_minimum_required(VERSION 3.5)

project(drogon_openwrt_webapi CXX)

# 强制设置cpp20
set(CMAKE_CXX_STANDARD 20)
#set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CheckIncludeFileCXX)


# 设置头文件路径
#include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
# 设置源文件，并设置别名SRC_FILES，方便其他地方引用
#aux_source_directory(${CMAKE_CURRENT_SOURCE_DIR}/source SRC_FILES)
# 指定头文件和连接库目录
#include_directories(
#        /usr/local/include
#)
#
#link_directories(
#        /usr/local/lib
#)

check_include_file_cxx(any HAS_ANY)
check_include_file_cxx(string_view HAS_STRING_VIEW)
check_include_file_cxx(coroutine HAS_COROUTINE)

# 如果用户已经设置了 CMAKE_CXX_STANDARD  set(CMAKE_CXX_STANDARD 20) 或者 cmake -DCMAKE_CXX_STANDARD=20 ..
if (NOT "${CMAKE_CXX_STANDARD}" STREQUAL "")
    # Do nothing
elseif (HAS_ANY AND HAS_STRING_VIEW AND HAS_COROUTINE)
    set(CMAKE_CXX_STANDARD 20)
elseif (HAS_ANY AND HAS_STRING_VIEW)
    set(CMAKE_CXX_STANDARD 17)
else ()
    set(CMAKE_CXX_STANDARD 14)
endif ()
#  上面的判断意思
#[[如果用户已经指定了 CMAKE_CXX_STANDARD
不修改

否则
如果编译器支持 any + string_view + coroutine
使用 C++20

否则如果支持 any + string_view
使用 C++17

否则
使用 C++14]]

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#[[add_executable(${PROJECT_NAME} main.cc
        models/UserContext.h
        models/RequestContext.h
        models/UserInfo.h
        plugins/cors.h)]]
add_executable(${PROJECT_NAME} main.cc)

# ##############################################################################
# If you include the drogon source code locally in your project, use this method
# to add drogon 
# add_subdirectory(drogon) 
# target_link_libraries(${PROJECT_NAME} PRIVATE drogon)
#
# and comment out the following lines
find_package(Drogon CONFIG REQUIRED)
find_package(redis++ CONFIG REQUIRED)

target_link_libraries(
        ${PROJECT_NAME}
        PRIVATE
        Drogon::Drogon
        redis++::redis++
)

# ##############################################################################

if (CMAKE_CXX_STANDARD LESS 17)
    message(FATAL_ERROR "c++17 or higher is required")
elseif (CMAKE_CXX_STANDARD LESS 20)
    message(STATUS "use c++17")
else ()
    message(STATUS "use c++20")
endif ()

if(MSVC)
    add_compile_options(
            /wd4251
            /wd4275
    )
    set(CMAKE_CXX_FLAGS_RELEASE
            "/O2 /GL"
    )
else ()
    set(CMAKE_CXX_FLAGS_RELEASE
    "-O3
     -march=native
     -flto
     -DNDEBUG"
    )
endif()

# 设置源文件
aux_source_directory(controllers CTL_SRC)
aux_source_directory(filters FILTER_SRC)
aux_source_directory(plugins PLUGIN_SRC)
aux_source_directory(models MODEL_SRC)

# 支持视图
#drogon_create_views(${PROJECT_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/views
#                    ${CMAKE_CURRENT_BINARY_DIR})

# use the following line to create views with namespaces.
# drogon_create_views(${PROJECT_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/views
#                     ${CMAKE_CURRENT_BINARY_DIR} TRUE)
# use the following line to create views with namespace CHANGE_ME prefixed
# and path namespaces.
# drogon_create_views(${PROJECT_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/views
#                     ${CMAKE_CURRENT_BINARY_DIR} TRUE CHANGE_ME)

target_include_directories(${PROJECT_NAME}
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
                                   ${CMAKE_CURRENT_SOURCE_DIR}/models)
target_sources(${PROJECT_NAME}
               PRIVATE
               ${SRC_DIR}
               ${CTL_SRC}
               ${FILTER_SRC}
               ${PLUGIN_SRC}
               ${MODEL_SRC})
# ##############################################################################
# uncomment the following line for dynamically loading views 
# set_property(TARGET ${PROJECT_NAME} PROPERTY ENABLE_EXPORTS ON)

# ##############################################################################

message(STATUS "检测最后的cpp版本：CMAKE_CXX_STANDARD=${CMAKE_CXX_STANDARD}")

# 测试
#add_subdirectory(test)
