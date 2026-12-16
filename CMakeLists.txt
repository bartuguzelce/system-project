cmake_minimum_required(VERSION 3.18)
project(sis VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)

# PostgreSQL C++ client library (libpqxx) and the C library it uses (libpq)
find_library(PQXX_LIBRARY pqxx REQUIRED)
find_library(PQ_LIBRARY pq REQUIRED)

# Core library: everything except main(), so tests can link against it
add_library(sis_core
    src/Cli.cpp
    src/Database.cpp
    src/Logger.cpp
    src/Validator.cpp
)
target_include_directories(sis_core PUBLIC include)
target_link_libraries(sis_core PUBLIC ${PQXX_LIBRARY} ${PQ_LIBRARY})

# Command-line application
add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)
