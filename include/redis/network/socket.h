#ifndef  __REDIS_SOCKET_SOCKET_H__
#define  __REDIS_SOCKET_SOCKET_H__

#include <netinet/in.h>
#include <netinet/tcp.h>
#include <cstdint>
#include <memory>

namespace redis {
namespace network {
class Socket {
public:
    /**
     * @brief An enum to enumerate the possible options that
     *        can be set
     */
    enum class SocketOption : uint8_t {
        ReuseAddress,   
    };
    
    /**
     * @brief Create a socket.
     *
     * @throws SocketCreationError
     */
    Socket();

    /**
     * @brief Default move constructor 
     */
    Socket(Socket&&) = default;
    
    /**
     * @brief Default r-value overloaded equals
     */
    Socket& operator=(Socket&&) = default;
    
    /**
     * @brief Destroy a socket (close its fd if opened)
     */
    ~Socket();

    void set_option(SocketOption option);

    /**
     * @brief Bind this socket to an address
     *
     * @param address IP address this socket will be bound to
     *                shift in each byte of the address.
     *
     * @param port Port this socket will be communicating on
     *             port \in [1, 2^16)
     *
     * @throws SocketBindError if bind encounters an error
     *         SocketStateError if not initialized.
     */
    void bind_socket(uint32_t address, uint16_t port);

    /**
     * @brief Start listening
     *
     * @throws SocketListenError if an error occurs from listening
     *         SocketTooManyConnections if num_connections > SOMAXCONN
     *         SocketStateError if not bound
     */
    void listen_socket(uint16_t num_connections);

    /**
     * @brief Accept a connection from a client
     *
     * @throws SocketAcceptError if an error occurs.
     *         SocketStateError if not listening
     */
    Socket accept_socket();

    /**
     * @brief Connect to a given address.
     *
     * @param address IP address of the server connect to.
     *                Shift in each byte of the address.
     *
     * @param port Port this socket will be communicating to
     *             port \in [1, 2^16)
     *
     * @throws SocketConnectError if connect() fails
     *         SocketStateError if not connected.
     */
    void connect_socket(uint32_t address, uint16_t port);

    /**
     * @brief Send all bytes of the message to the target otherwise panic
     *
     * @throw SendError if there is an issue when sending
     *        SocketStateError if not live or connected
     */
    void send_all(const uint8_t *buf, size_t num_bytes);

    /**
     * @brief Receive until the connection has closed.
     *
     * @throw ReceiveError if there is an issue when sending
     *        SocketStateError if not live or connected
     */
    void receive_all(uint8_t *buf, size_t num_bytes);


private:
    /**
     * @brief Create a Socket object without a fd 
     *        (for accept)
     */
    Socket(bool _dummy);

    /**
     * @brief An enum to maintain the state
     *        of the socket, and ensure methods
     *        are being called only with proper 
     *        initialization
     */
    enum class SocketState : uint8_t {
        // Socket type agnostic
        UNINITIALIZED,
        INITIALIZED,

        // Server
        BOUND,
        LISTENING,
        CONNECTED,
        
        // Peer socket created by accept_socket()
        UNBOUND,

        // Client
        LIVE
    };

    
    int fd;
    std::unique_ptr<sockaddr_in> addr;
    SocketState socket_state;
    
public:
    /**
     * @brief Overloaded >> friend function.
     */
    friend std::ostream& operator<<(std::ostream &os, const SocketState &socket_state);
 
    /**
     * @brief Overloaded >> friend function.
     */
    friend std::ostream& operator<<(std::ostream &os, const Socket &s);
};

} // network
} // redis


#endif //__REDIS_SOCKET_SOCKET_H__
