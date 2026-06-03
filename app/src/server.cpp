#include "redis/protocol/service.h"

int main(int argc, char **argv) {
    redis::protocol::Server server(0, 50'000, 128);
    server.run();
    return 0;
}
