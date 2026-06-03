#include "redis/protocol/service.h"

int main(int argc, char **argv) {
    redis::protocol::Client client(0, 50'000);
    client.run();
    return 0;
}
