#include "redis/redis.h"

#include <cstring>
#include <iostream>
#include <stdexcept>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>

namespace redis {
namespace net {

Server::Server() 
    : sock_fd(0)
    , addr({}) {
    // Create the socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);    
    if (sock_fd == -1) {
        perror("socket");
        throw std::runtime_error("Failed to make socket");
    }

    // Set SO_REUSEADDR true
    int val = 1;
    int res = setsockopt(sock_fd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val));
    if (res == -1) {
        perror("setsockopt");
        throw std::runtime_error("Failed to set socket option");
    }

    // Clear out the address field.
    memset(&addr, 0, sizeof(addr));

    // Set address options
    addr.sin_family = AF_INET;
    addr.sin_port = htons(50'000);     // port
    addr.sin_addr.s_addr = htonl(0); // 0.0.0.0

    // Bind to the address
    res = bind(sock_fd, reinterpret_cast<const sockaddr *>(&addr), sizeof(addr));
    if (res == -1) {
        perror("bind");
        throw std::runtime_error("Failed to bind socket");
    }

    // Try to start listening on the address.
    res = listen(sock_fd, SOMAXCONN);
    if (res == -1) {
        perror("listen");
        throw std::runtime_error("Failed to begin listening on socket");
    }
}
void Server::run() {
    char buf[MAX_BUF];
    int bytes_recd, connect_fd, written;
    socklen_t len = sizeof(addr);
    
    while (true) {
        connect_fd = accept(sock_fd, reinterpret_cast<sockaddr *>(&addr), &len);
        if (connect_fd == -1) {
            perror("accept");
            goto restart;
        }
        std::cout << "got a connection\n";
    
        bytes_recd = recv(connect_fd, buf, MAX_BUF, 0);
        if (bytes_recd == -1) {
            perror("recv");
            goto close_socket;
        } else if (bytes_recd == 0) {
            std::cout << "connection closed.\n";
            goto restart; // the assumption is that the fd was closed by the client.
        }
        std::cout << "got " << bytes_recd << " bytes back\n";

        written = 0;
        while(written < bytes_recd) {
            int bytes_sent = send(connect_fd, buf + written, bytes_recd - written, 0);
            if (bytes_sent == -1) {
                perror("send");
                goto close_socket;
            }

            written += bytes_sent;
        }

    close_socket:
        close(connect_fd);
        std::cout << "closed the socket\n"; 
    
    restart: 
        continue;
    }
}

Client::Client() {}
void Client::run() {}

}
}
