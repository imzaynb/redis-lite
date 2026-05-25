#ifndef  __REDIS_REDIS_H__
#define  __REDIS_REDIS_H__

#include <cstdint>
#include <netinet/in.h>

const int MAX_BUF = 4096;

namespace redis {
namespace net {

class Server {
public:
    Server();

    void run();

private: 
    uint32_t sock_fd;
    sockaddr_in addr;
};

class Client {
public:
    Client();

    void run();

private:
    uint32_t sock_fd;
};

}
} // redis

#endif //__REDIS_REDIS_H__
