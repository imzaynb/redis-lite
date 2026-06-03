#include "redis/network/socket.h"

#include "redis/network/errors.h"

#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

namespace redis {
namespace network {

Socket::Socket() 
    : fd(0)
    , addr(std::make_unique<sockaddr_in>())
    , socket_state(SocketState::UNINITIALIZED) {
    fd = socket(AF_INET, SOCK_STREAM, 0); 
    if (fd == -1) {
        throw SocketCreationError(strerror(errno));
    }

    // Update socket state
    socket_state = SocketState::INITIALIZED;
}

Socket::Socket(bool _dummy) 
    : fd(0)
    , addr(std::make_unique<sockaddr_in>())
    , socket_state(SocketState::UNBOUND) {
}

Socket::~Socket() {
    if (socket_state != SocketState::UNINITIALIZED 
    &&  socket_state != SocketState::UNBOUND) {
        close(fd);
    }
}


void Socket::set_option(SocketOption option) {
    switch(option) {
        case SocketOption::ReuseAddress: {
            int val = 1;
            int res = setsockopt(
                fd, 
                SOL_SOCKET, 
                SO_REUSEADDR, 
                &val, 
                sizeof(val)
            );
            if (res == -1) {
                throw SocketSetOptionError(strerror(errno));
            }
        }
    }
}

void Socket::bind_socket(uint32_t address, uint16_t port) {
    if (socket_state != SocketState::INITIALIZED) {
        throw SocketStateError("Socket state must be initialized to bind.");
    }

    // Clear out the address field.
    memset(addr.get(), 0, sizeof(*addr));

    // Set address options
    addr->sin_family = AF_INET;
    addr->sin_addr.s_addr = htonl(address); 
    addr->sin_port = htons(port);    

    // Bind to the address
    int res = bind(
        fd, 
        reinterpret_cast<const sockaddr *>(addr.get()), 
        sizeof(*addr)
    );

    if (res == -1) {
        throw SocketBindError(strerror(errno));
    }

    // Update SocketState
    socket_state = SocketState::BOUND;
}

void Socket::listen_socket(uint16_t num_connections) {
    if (socket_state != SocketState::BOUND) {
        throw SocketListenError("Socket state must be bound before listening");
    }

    if (num_connections > SOMAXCONN) {
        throw SocketTooManyConnections("Please provide a value less than 'SOMAXCONN'");
    }

    int res = listen(fd, num_connections);
    if (res == -1) {
        throw SocketListenError(strerror(errno));
    }

    // Update SocketState
    socket_state = SocketState::LISTENING;
}

Socket Socket::accept_socket() {
    if (socket_state != SocketState::LISTENING) {
        throw SocketStateError("Socket must be listening to accept.");    
    }

    Socket peer(true);

    socklen_t len = sizeof(*peer.addr);
    socklen_t original_len = len;
    memset(peer.addr.get(), 0, len);
    
    int connect_fd = accept(
        fd, 
        reinterpret_cast<sockaddr *>(peer.addr.get()), 
        &len
    );
   
    if (connect_fd == -1) {
        throw SocketAcceptError(strerror(errno));
    }

    if (len > original_len) {
        throw SocketAcceptError("An address with format larger than IPv4 was returned.");
    }

    peer.fd = connect_fd;
    peer.socket_state = SocketState::CONNECTED;

    return peer;
}
    
void Socket::connect_socket(uint32_t address, uint16_t port) {
    if (socket_state != SocketState::INITIALIZED) {
        throw SocketStateError("Socket must be initialized to connect.");
    }

    // Clear out the address field.
    memset(addr.get(), 0, sizeof(*addr));

    // Set address options
    addr->sin_family = AF_INET;
    addr->sin_addr.s_addr = htonl(address);     // 0.0.0.0
    addr->sin_port = htons(port); // port
    
    // Connect
    int res = connect(fd, 
        reinterpret_cast<const sockaddr *>(addr.get()), 
        sizeof(*addr)
    );

    if (res == -1) {
        throw SocketConnectError(strerror(errno));
    }

    socket_state = SocketState::LIVE;
}

void Socket::send_all(const uint8_t *buf, size_t num_bytes) {
    if (socket_state != SocketState::LIVE 
    &&  socket_state != SocketState::CONNECTED) {
        throw SocketStateError("Socket must be connected (server) or live (client)");
    }

    size_t written = 0;
    while(written < num_bytes) {
        ssize_t bytes_sent = send(fd, buf + written, num_bytes - written, 0);
        if (bytes_sent <= 0) {
            throw WriteError(strerror(errno));
        }

        if (bytes_sent > num_bytes - written) {
            throw WriteError("More bytes sent than expected!");
        }

        written += bytes_sent;
    }
}

void Socket::receive_all(uint8_t *buf, size_t num_bytes) {
    if (socket_state != SocketState::LIVE 
    &&  socket_state != SocketState::CONNECTED) {
        throw SocketStateError("Socket must be connected (server) or live (client)");
    }
   
    size_t read = 0;
    while (read < num_bytes) {
        ssize_t bytes_read = recv(fd, buf + read, num_bytes - read, 0);

        if (bytes_read <= 0) {
            throw ReadError(strerror(errno));
        }

        if (bytes_read > num_bytes - read) {
            throw ReadError("Read more bytes than expected!!");
        }

        read += bytes_read;
    }
}

std::ostream& operator<<(std::ostream &os, const Socket::SocketState &socket_state) {
    switch (socket_state) {
        case Socket::SocketState::INITIALIZED: 
            return os << "SocketState(INITIALIZED)"; 
            break;
        case Socket::SocketState::UNINITIALIZED: 
            return os << "SocketState(UNINITIALIZED)"; 
            break;
        case Socket::SocketState::BOUND: 
            return os << "SocketState(BOUND)"; 
            break;
        case Socket::SocketState::LISTENING: 
            return os << "SocketState(LISTENING)"; 
            break;
        case Socket::SocketState::CONNECTED: 
            return os << "SocketState(CONNECTED)"; 
            break;
        case Socket::SocketState::UNBOUND: 
            return os << "SocketState(UNBOUND)"; 
            break;
        case Socket::SocketState::LIVE: 
            return os << "SocketState(LIVE)"; 
            break;
    }
}

std::ostream& operator<<(std::ostream &os, const Socket &s) {
    return os << "Socket {\n"
              "    fd=" << s.fd << ",\n"
              "    addr {\n"
              "        addr->addr=" << s.addr->sin_addr.s_addr << ",\n"
              "        addr->port=" << s.addr->sin_port << ",\n"
              "    },\n"
              "    socket_state=" << s.socket_state << "\n"
              "}\n";
}
} // network
} // redis
