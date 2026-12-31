cmake_minimum_required(VERSION 3.10)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
project(lldb-dap-prototype)

set(CMAKE_AUTOMOC ON)

add_executable(lldb-dap-prototype
        main.cpp
        dap_processor/DapProcessor.h
        dap_processor/DapProcessor.cpp
        dap_session/DapSession.h
        dap_session/DapSession.cpp
        dap_session/DebuggerState.h
)

find_package(Qt6 REQUIRED COMPONENTS Core)

target_link_libraries(lldb-dap-prototype PRIVATE Qt6::Core)

target_include_directories(lldb-dap-prototype PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

install(TARGETS lldb-dap-prototype RUNTIME DESTINATION bin)
