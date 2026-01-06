# CMakeLists.txt
cmake_minimum_required(VERSION 3.14)
project(SerialPortLib LANGUAGES C CXX)

# 设置 C/C++ 标准
set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加 include 目录到全局（或按目标添加）
include_directories(include)

# ==============================
# 1. 构建核心库（静态库）
# ==============================
add_library(serialport STATIC
    src/serial.c
    src/serialpp.cpp
)

# 设置公共头文件目录（供链接者使用）
target_include_directories(serialport PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# ==============================
# 2. 构建 C 示例
# ==============================
add_executable(c_example examples/c_example.c)
target_link_libraries(c_example PRIVATE serialport)

# ==============================
# 3. 构建 C++ 示例
# ==============================
add_executable(cpp_example examples/cpp_example.cpp)
target_link_libraries(cpp_example PRIVATE serialport)

# ==============================
# （可选）安装规则
# ==============================
# install(TARGETS serialport
#     LIBRARY DESTINATION lib
#     ARCHIVE DESTINATION lib
# )
# install(FILES include/serial.h include/serialpp.hpp
#     DESTINATION include
# )