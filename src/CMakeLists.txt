# ===================== #
# 1. Socket Layer       #
# ===================== #
add_library(redis_network
  STATIC
    network/socket.cpp
)

target_include_directories(redis_network
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
    $<INSTALL_INTERFACE:include>
)


# ===================== #
# 2. Runtime Layer      #
# ===================== #
add_library(redis_runtime 
  STATIC
    runtime/event_loop.cpp
)

target_include_directories(redis_runtime
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(redis_runtime
  PUBLIC 
    redis_network
)

# ===================== #
# 3. Protocol Layer     #
# ===================== #
add_library(redis_protocol 
  STATIC
    protocol/service.cpp # temporary
)

target_include_directories(redis_protocol
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(redis_protocol 
  PUBLIC 
    redis_runtime
    redis_network
)
