#ifndef  __REDIS_REDIS_H__
#define  __REDIS_REDIS_H__

#include "redis/socket.h"
#include <cstdint>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netinet/in.h>

const int MAX_BUF = 4096;

namespace redis {
namespace net {

enum class MessageType : uint32_t {
    TEXT_MESSAGE
};

class Server {
public:
    Server(uint32_t address, uint16_t port, uint16_t num_connections);

    void run();

private: 
    Socket s;
};

class Client {
public:
    Client(uint32_t connect_address, uint16_t connect_port);

    void run();

private:
    Socket s;
};

} // net
} // redis

#endif //__REDIS_REDIS_H__
