cmake_minimum_required(VERSION 3.16.3)
project(echoServer)

set(CMAKE_CXX_STANDARD 11)

# 服务端可执行文件
add_executable(echo_server server.cpp)

# 客户端可执行文件  
add_executable(echo_client client.cpp)

# 保留原来的Hello World程序（可选）
add_executable(echoServer main.cpp)
