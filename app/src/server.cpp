#include "redis/redis.h"

int main(int argc, char **argv) {
    redis::net::Server server(0, 50'000, 128);
    server.run();
    return 0;
}
