# Header-only / templated math library
# add_library(rsa_math INTERFACE)
#
# target_include_directories(rsa_math
#   INTERFACE
#   $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include/rsa_math>
#   $<INSTALL_INTERFACE:include/rsa_math>
# )
#
# add_library(rsa_io INTERFACE)
# target_include_directories(rsa_io
#   INTERFACE
#   $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include/rsa_io>
#   $<INSTALL_INTERFACE:include/rsa_io>
# )
#
# Static library (compiled artifacts)
add_library(redis_lib STATIC
  redis/redis.cpp
  redis/socket.cpp
)

# target_link_libraries(rsa_lib PUBLIC 
#   rsa_math
# )

target_include_directories(redis_lib
  PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include/redis_lib>
  $<INSTALL_INTERFACE:include/redis_lib>
)


