cmake_minimum_required(VERSION 3.12)
project(asyncPortScanner VERSION 1.0)

set(CMAKE_CXX_STANDART 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror -pedantic")
endif()

add_executable(port_scanner
    src/main.cpp
    src/scanner.cpp
    src/argument_parser.cpp)

target_include_directories(port_scanner PRIVATE include)

if(CMAKE_SYSTEM_NAME MATCHES "Linux")
    target_link_libraries(port_scanner pthread)
endif()

set_target_properties(port_scanner PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

