#ifndef  __REDIS_RUNTIME_EVENT_LOOP_H__
#define  __REDIS_RUNTIME_EVENT_LOOP_H__

#include <memory>
#include <sys/epoll.h>
#include <fcntl.h>

#include "redis/protocol/application.h"

namespace redis {
namespace runtime {

const uint32_t MAX_EVENTS = 10;

class Runtime {
public:
    /**
     * @brief Construct a runtime instance.
     */
    Runtime();

    /**
     * @brief Destruct a runtime instance.
     */
    ~Runtime();

    /**
     * @brief Register a listening socket with the epoll instance
     *
     * TODO: Only 1 listener?
     */
    void register_listening(int fd);
    
    /**
     * @brief Maintain the runtime's event loop
     */
    void run();

private:
    /**
     * @brief When the listening socket is ready to accept, handle the accept
     *
     * TODO: Move this to application layer, have this layer be inserted
     */
    void handle_accept();


private: // members
    enum class RuntimeState {
        UNINITIALIZED,
        INITIALIZED,
        LISTENING_REGISTERED,
        RUNNING
    };

    int epoll_fd; 
    int listen_socket;
    RuntimeState runtime_state;
    std::unique_ptr<protocol::Application> app;
};

} // runtime
} // redis

#endif //__REDIS_RUNTIME_EVENT_LOOP_H__
