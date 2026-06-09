#ifndef  __REDIS_PROTOCOL_APPLICATION_H__
#define  __REDIS_PROTOCOL_APPLICATION_H__

namespace redis {
namespace protocol {

class Application {
public: 
    /**
     * @brief What logic should the application do when a client accepts?
     */
    virtual void handle_accept() = 0;

    /**
     * @brief What logic should the application do when the server wants to read?
     */
    virtual void handle_read(int fd) = 0;

    /**
     * @brief What logic should the application do when the server wants to write?
     */
    virtual void handle_write(int fd) = 0;

    /**
     * @brief Pure virtual functions need a virtual destructor
     */
    virtual ~Application() = default;
};

} // protocol
} // redis

#endif //__REDIS_PROTOCOL_APPLICATION_H__
