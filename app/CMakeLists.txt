add_executable(redis_ex_server
  src/server.cpp
)

target_link_libraries(redis_ex_server PRIVATE
  redis_protocol
)

add_executable(redis_ex_client
  src/client.cpp
)

target_link_libraries(redis_ex_client PRIVATE
  redis_protocol
)
