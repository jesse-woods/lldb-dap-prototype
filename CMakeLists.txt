cmake_minimum_required(VERSION 3.10)

project(dap_testing)

add_executable(dap_testing main.cpp)

install(TARGETS dap_testing RUNTIME DESTINATION bin)
