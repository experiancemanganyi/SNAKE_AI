cmake_minimum_required(VERSION 3.10)
project(GeneticTradingVisual)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(sfml-all REQUIRED)
find_package(CURL REQUIRED)
find_package(ZLIB REQUIRED)

include_directories(${SFML_INCLUDE_DIR})
include_directories(${CURL_INCLUDE_DIRS})
include_directories(${ZLIB_INCLUDE_DIRS})

set(SOURCES
    genetic_trader_visual_final.cpp
)

add_executable(trading_visual ${SOURCES})

target_link_libraries(trading_visual 
    ${SFML_LIBRARIES}
    ${CURL_LIBRARIES}
    ${ZLIB_LIBRARIES}
    sfml-graphics
    sfml-window
    sfml-system
    pthread
)