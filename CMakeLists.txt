cmake_minimum_required(VERSION 3.10)

project(lldb-dap-prototype)

set(CMAKE_AUTOMOC ON)

add_executable(lldb-dap-prototype
        main.cpp
        dap_processor/DapProcessor.h
        dap_processor/DapProcessor.cpp
)

find_package(Qt6 REQUIRED COMPONENTS Core)

target_link_libraries(lldb-dap-prototype PRIVATE Qt6::Core)


install(TARGETS lldb-dap-prototype RUNTIME DESTINATION bin)
