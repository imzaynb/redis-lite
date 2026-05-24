# To run (in the build/ directory): cmake -DCMAKE_CXX_COMPILER=clang++-20 -GNinja ..

cmake_minimum_required(VERSION 3.12)
project(ProjectNameHere LANGUAGES CXX)   # TODO: Change Name

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Generate compile_commands.json that clangd uses to read project
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Add executable from source file
add_executable(main                      # TODO: Change the name of the executable.
	main.cpp                               # TODO: Add files necessary.
)	

# These are needed to tell clang to use libc++
target_compile_options(main PRIVATE -stdlib=libc++)
target_link_options(main PRIVATE -lc++ -lc++abi)
