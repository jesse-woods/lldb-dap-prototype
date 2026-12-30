
# LLDB-DAP Client

An experimental C++ and Qt 6 implementation of a Debug Adapter Protocol (DAP) client for LLDB.

This project serves as a standalone testing environment for exploring DAP communication and Qt's asynchronous process management before implementing LLDB-DAP support in KDevelop.

## Current Progress

- [x] Asynchronous process management using QProcess
- [x] Qt signals and slots integration
- [x] JSON request serialization
- [x] DAP message framing
- [x] Successful initialization handshake with LLDB-DAP
- [ ] Incoming message buffering and parsing
- [ ] Response and event dispatching
- [ ] Debugging session management
- [ ] Graceful disconnection and shutdown

## Dependencies

- C++
- Qt 6 Core
- CMake
- LLDB-DAP

## Project Status

Early-stage experimental implementation. Not intended for production use.
