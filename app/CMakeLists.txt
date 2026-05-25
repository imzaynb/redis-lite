add_executable(redis_ex_server
  src/server.cpp
)

target_link_libraries(redis_ex_server PRIVATE
  redis_lib
)
