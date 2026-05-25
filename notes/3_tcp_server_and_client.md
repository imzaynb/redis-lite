# Writing a simple TCP Server and Client
I already have a lot of experience with the socket API and am comfortable enough reading the man pages to throw together a simple TCP server. However, for the sake of beating a dead horse, I will do so.


## Interesting bits
Here is a discussion of [what the meaning of `soreuseaddr` is](https://stackoverflow.com/questions/3229860/what-is-the-meaning-of-so-reuseaddr-setsockopt-option-linux/3233022#3233022)

There is a libc function called `readv` which allows read calls with multiple buffers called I/O Vectors (see `man iovec`). Pretty interesting stuff.
