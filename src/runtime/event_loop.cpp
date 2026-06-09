#include "redis/runtime/event_loop.h"

#include "redis/runtime/errors.h"

#include <netinet/in.h>
#include <unistd.h>
#include <string.h>

namespace redis {
namespace runtime {

Runtime::Runtime() 
    : epoll_fd(-1)
    , runtime_state(RuntimeState::UNINITIALIZED) {
    epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) {
        throw EpollConstructionError(strerror(errno));
    }

    runtime_state = RuntimeState::INITIALIZED;
}
    
Runtime::~Runtime() {
    if (epoll_fd != -1) {
        close(epoll_fd);
    }
}

void Runtime::run() {
    if (runtime_state != RuntimeState::LISTENING_REGISTERED) {
        throw RuntimeStateError("Runtime must have a listening socket registered to begin polling.");
    }

    epoll_event ev, events[MAX_EVENTS];
    while (true) {
        int ready_events = epoll_wait(epoll_fd, events, MAX_EVENTS, /*__timeout=*/ -1);

        // According to `man epoll_wait` it seems this is really only the case if a signal is triggered.
        if (ready_events == -1) {
            throw EpollWaitError(strerror(errno));
        }

        for (epoll_event *event = events; event < events + ready_events; ++event) {
            if (event->data.fd == listen_socket) {
                sockaddr_in addr{};
                socklen_t addrlen;
                // Should we create this socket
                int conn_socket = accept(listen_socket, reinterpret_cast<sockaddr *>(&addr), &addrlen);
                if (conn_socket == -1) {
                    throw RuntimeError(strerror(errno));
                }
                 
                // At each loop iteration if READ
                // 1. Do a non-blocking read
                // 2. Add new data to incoming buffer
                // 3. Try to parse the accumulated buffer
                //    If not enough data, do nothing
                // 4. Process the parsed message
                // 5. Remove the message from Conn::incoming buffer
                //
                // At each loop iteration if WRITE
                // Since writes are now NON BLOCKING can't write to sockets at will
                // can only write to sockets iff the socket is ready to write
                //
                // Response data must be stored in outgoing buffer until we can write

                handle_accept();
                ev.events = EPOLLIN | EPOLLET; // edge triggered, means that it only triggers when something changes.
    
                
            }
            // Look up the fd in a table of FDs
        }
    }
}

void Runtime::register_listening(int fd) {
    if (fd == -1) {
        throw RuntimeError("Listening socket is -1. Please give valid listening socket.");
    }
    listen_socket = fd;
    runtime_state = RuntimeState::LISTENING_REGISTERED; 
}

}
}
