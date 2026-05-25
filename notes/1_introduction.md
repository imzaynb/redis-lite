# Introduction
## What is Redis?
Redis is the most popular in-memory key-value store. Used primarily for caching as no storage is faster than memory. Caching servers are critical to scaling.

A cache server is typically `map<string, string>` over a network. But in Redis "value" is not just a string, but can be
- hash
- list
- sorted set


Thus, it can also be called "the data structure server".
