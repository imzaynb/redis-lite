#ifndef  __REDIS_SOCKET_ERRORS_H__
#define  __REDIS_SOCKET_ERRORS_H__

#include <stdexcept>

namespace redis {
namespace network {

// Socket creation/manipulation errors
class SocketError : public std::runtime_error {
public:
    explicit SocketError(const char *message) noexcept
        : std::runtime_error(message) {}
};

class SocketCreationError : public SocketError {
public:
    explicit SocketCreationError(const char *message) noexcept
        : SocketError(message) {}
};

class SocketSetOptionError : public SocketError {
public:
    explicit SocketSetOptionError(const char *message) noexcept
        : SocketError(message) {}
};

class SocketBindError : public SocketError {
public:
    explicit SocketBindError(const char *message) noexcept
        : SocketError(message) {}
};

class SocketListenError : public SocketError {
public:
    explicit SocketListenError(const char *message) noexcept
        : SocketError(message) {}
};

class SocketTooManyConnections : public SocketError {
public:
    explicit SocketTooManyConnections(const char *message) noexcept
        : SocketError(message) {}
};

class SocketAcceptError : public SocketError {
public:
    explicit SocketAcceptError(const char *message) noexcept
        : SocketError(message) {}
};

class SocketConnectError : public SocketError {
public:
    explicit SocketConnectError(const char *message) noexcept
        : SocketError(message) {}
};

// Read-related errors
class ReadError : public std::runtime_error {
public:
    explicit ReadError(const char *message) noexcept
        : std::runtime_error(message) {}
};

// Write-related errors
class WriteError : public std::runtime_error {
public:
    explicit WriteError(const char *message) noexcept
        : std::runtime_error(message) {}
};

class SocketStateError : public std::runtime_error {
public:
    explicit SocketStateError(const char *message) noexcept
        : std::runtime_error(message) {}

};

} // network
} // redis

#endif //__REDIS_SOCKET_ERRORS_H__
