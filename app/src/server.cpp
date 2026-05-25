#include "redis/redis.h"

int main(int argc, char **argv) {
    redis::net::Server server;
    server.run();
    return 0;
}
