#ifndef  __REDIS_PROTOCOL_REDIS_APP_H__
#define  __REDIS_PROTOCOL_REDIS_APP_H__

#include "redis/protocol/application.h"

namespace redis {
namespace protocol {

class RedisApplication : public Application {
public:
  RedisApplication(const RedisApplication&) = default;
  RedisApplication(RedisApplication&&) = default;
  RedisApplication& operator=(const RedisApplication&) = default;
  RedisApplication& operator=(RedisApplication&&) = default;
  /**
   * @brief What logic should the application do when a client accepts?
   */
  void handle_accept();

  /**
   * @brief What logic should the application do when the server wants to read?
   */
  void handle_read(int fd);

  /**
   * @brief What logic should the application do when the server wants to write?
   */
  void handle_write(int fd);
};

} // protocol
} // redis

#endif //__REDIS_PROTOCOL_REDIS_APP_H__
