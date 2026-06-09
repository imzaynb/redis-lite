#ifndef  __REDIS_RUNTIME_ERRORS_H__
#define  __REDIS_RUNTIME_ERRORS_H__

#include <stdexcept>
namespace redis {
namespace runtime {

// Runtime errors
class EpollError : public std::runtime_error {
public:
    explicit EpollError(const char *message) noexcept
        : std::runtime_error(message) {}
};

class EpollConstructionError : public EpollError {
public:
    explicit EpollConstructionError(const char *message) noexcept
        : EpollError(message) {}
};

class EpollWaitError : public EpollError {
public:
    explicit EpollWaitError(const char *message) noexcept
        : EpollError(message) {}
};

class RuntimeError : public std::runtime_error {
public:
    explicit RuntimeError(const char *message) noexcept
        : std::runtime_error(message) {}
};

class RuntimeStateError : public RuntimeError {
public:
    explicit RuntimeStateError(const char *message) noexcept
        : RuntimeError(message) {}
};


}
}

#endif //__REDIS_RUNTIME_ERRORS_H__
