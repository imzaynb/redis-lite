# Socket Programming
## About TCP
TCP doesn't produce messages; it just produces a continuous stream of bytes, with, crucially, _no internal boundaries_. Interpreting the byte stream is the job of the layer on top of TCP, an application protocol.

## Data Serialization
You must know how to serialize (object -> bytes) and deserialize (bytes -> object) for any object you send over the network.

## Network Layers
Network packets are like ogres, uh, I mean onions. There are layers. 

At the outermost layer is the ethernet frame, inside of which is an IP packet, inside of which is a TCP(or UDP) packet, inside of which is your message. 

Each layer provides an important function.

### IP
When sending data over the internet (which could be wireless or wired/ethernet) you often can't send the entire thing at once (e.g. a large file). This is because packet integrity decreases with the size of the packet. Also, some integrity functions like checksums would grow huge. Thus, data must be chunked into smaller units called IP packets. IP is the "mail man" of the internet, telling packets how to get to their destination

### Ports
A given house (IP address) may have many doors by which they can accept incoming messages. These doors are ports. And your machine can have up to 2^16 ports. Typically different applications will claim a port (e.g. 443 for HTTPS, 80 for HTTP, etc). Ports allow messages to "demultiplex" or go from the general IP address to the specific application.

### TCP
TCP provides a layer of reliable & ordered bytes on top of IP packets. Allows for retransmission and reordering automatically.

### What do we care about?
\*nix systems handle the IP level and below with the socket interface. We only need to deal with TCP/UDP and above.

### UDP or TCP?
If you want low-latency "spray and pray" type networking, opt for UDP. If you want slightly higher latency but reliable/ordered networking, opt for TCP. Their semantics are not compatible, once you choose one, you will have to stick with it, unless you want to make a wrapper or converter on top of each layer.

## Socket Programming
A socket is a file descriptor which, for the layman, is just unique integer ``naming'' a network connection active on your machine.

### Server Side
There are a couple of steps to creating a functioning "loop" from the server-side. Using a `python`-like pseudo code:
```python
fd = socket()
bind(fd, address)
listen(fd)
while True:
    conn_fd = accept(fd)
    do_something_with(conn_fd)
    close(conn_fd)
```

### Client Side
There are, admittedly, less steps to create a client-side application:
```python
fd = socket()
connect(fd, address)
do_something_with(fd)
close(fd)
```

You can use `setsockopt` to set options on sockets.

### Uhhh... Wanna Talk?
You can use the `send`/`recv` API calls on a `sock_fd` to send and receive data. They are thin wrappers on top of the `read`/`write` syscalls.

