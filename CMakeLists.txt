cmake_minimum_required(VERSION 3.20)
project(HFTSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Performance and quality flags
if(MSVC)
    add_compile_options(/W4 /WX /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror -O3 -march=native)
endif()

# Directories
include_directories(src)

# Core sources
set(CORE_SOURCES
    src/main.cpp
    src/marketdata/FeedHandler.cpp
    src/engine/OrderBook.cpp
    src/engine/MatchingEngine.cpp
    src/simulator/Exchange.cpp
)

add_executable(hft_sim ${CORE_SOURCES})

# Future: Add tests
enable_testing()
add_executable(test_orderbook 
    tests/test_orderbook.cpp 
    src/engine/OrderBook.cpp
)
add_test(NAME OrderBookTest COMMAND test_orderbook)
