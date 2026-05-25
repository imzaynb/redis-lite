cmake_minimum_required(VERSION 3.12)
project(Redis 
  VERSION 1.0
  DESCRIPTION "Redis Implementation"
  LANGUAGES CXX
) 

# Define Options
option(BUILD_TESTS "Build unit tests" OFF)

# Make compile_commands.json for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Project settings
## Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(src)
add_subdirectory(app)

if(BUILD_TESTS)
  include(CTest)
  enable_testing()
  add_subdirectory(tests)
endif()

# These are needed to tell clang to use libc++
# target_compile_options(main PRIVATE -stdlib=libc++)
# target_link_options(main PRIVATE -lc++ -lc++abi)
