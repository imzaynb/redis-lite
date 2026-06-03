#include "redis/protocol/service.h"

#include "redis/network/socket.h"

#include <cstring>
#include <iostream>

#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>

using namespace redis::network;

namespace redis {
namespace protocol {

Server::Server(uint32_t address, uint16_t port, uint16_t num_connections) 
    : s() {
    s.set_option(Socket::SocketOption::ReuseAddress);
    s.bind_socket(address, port);
    s.listen_socket(num_connections);
}

void Server::run() {
    uint8_t buf[MAX_BUF];

    while (true) {
        Socket peer = s.accept_socket();

        memset(buf, 0, sizeof(buf));
        peer.receive_all(buf, sizeof(MessageType));

        uint32_t type = *reinterpret_cast<uint32_t *>(buf);
        if (type != (uint32_t)MessageType::TEXT_MESSAGE) {
            throw std::runtime_error("Message type unknown.");
        }

        memset(buf, 0, MAX_BUF);
        peer.receive_all(buf, MAX_BUF);
        std::cout << "[TEXT_MESSAGE <<] " << buf << "\n";

        peer.send_all(buf, MAX_BUF);
        std::cout << "[TEXT_MESSAGE >>] " << buf << "\n";
    }
}

Client::Client(uint32_t connect_address, uint16_t connect_port) {
    s.connect_socket(connect_address, connect_port); 
}


void Client::run() {
    uint8_t buf[MAX_BUF];

    MessageType type = MessageType::TEXT_MESSAGE;
    memcpy(buf, &type, sizeof(MessageType));
    s.send_all(buf, sizeof(MessageType));
   
    memset(buf, 0, MAX_BUF);
    snprintf(reinterpret_cast<char *>(buf), MAX_BUF, "Hello world!");
    std::cout << "[TEXT_MESSAGE >>] " << buf << "\n";
    s.send_all(buf, MAX_BUF);

    memset(buf, 0, MAX_BUF);
    s.receive_all(buf, MAX_BUF);
    std::cout << "[TEXT_MESSAGE <<] " << buf << "\n";
}

} // protocol
} // redis
