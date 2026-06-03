#include "redis/redis.h"

int main(int argc, char **argv) {
    redis::net::Client client(0, 50'000);
    client.run();
    return 0;
}
