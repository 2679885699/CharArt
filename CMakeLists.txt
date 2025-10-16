cmake_minimum_required(VERSION 3.27)
project(CharArt)

set(CMAKE_CXX_STANDARD 17)

# 设置编译选项
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# OpenGL
find_package(OpenGL REQUIRED)

add_subdirectory(3rdparty)
add_subdirectory(src)

# 允许通过-DBUILD_TESTS=OFF关闭测试
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()

# 复制资源文件夹到构建目录
add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/res
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/res ${CMAKE_BINARY_DIR}/res
    DEPENDS ${CMAKE_SOURCE_DIR}/res
    COMMENT "Copying resources to build directory..."
)
add_custom_target(copy_resources ALL DEPENDS ${CMAKE_BINARY_DIR}/res)
