cmake_minimum_required(VERSION 3.18)
project(sis VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)

option(SIS_BUILD_TESTS "Build unit and integration tests (requires GoogleTest)" ON)

# PostgreSQL C++ client library (libpqxx) and the C library it uses (libpq)
find_library(PQXX_LIBRARY pqxx REQUIRED)
find_library(PQ_LIBRARY pq REQUIRED)

# Core library: everything except main(), so tests can link against it
add_library(sis_core
    src/Cli.cpp
    src/Database.cpp
    src/Logger.cpp
    src/TextUtils.cpp
    src/Validator.cpp
)
target_include_directories(sis_core PUBLIC include)
target_link_libraries(sis_core PUBLIC ${PQXX_LIBRARY} ${PQ_LIBRARY})

# Command-line application
add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)

# Tests: run with "ctest" (or ./scripts/test.sh); select with -L unit / -L integration
if(SIS_BUILD_TESTS)
    enable_testing()
    find_package(GTest REQUIRED)

    # Unit tests: pure logic, no database
    add_executable(unit_tests
        tests/unit/test_cli.cpp
        tests/unit/test_validator.cpp
        tests/unit/test_text_and_log.cpp
    )
    target_link_libraries(unit_tests PRIVATE sis_core GTest::gtest_main)
    add_test(NAME unit_tests COMMAND unit_tests)
    set_tests_properties(unit_tests PROPERTIES LABELS unit)

    # Integration tests: need a running PostgreSQL (DB_* environment variables)
    add_executable(integration_tests
        tests/integration/test_database.cpp
    )
    target_link_libraries(integration_tests PRIVATE sis_core GTest::gtest_main)
    add_test(NAME integration_tests COMMAND integration_tests)
    set_tests_properties(integration_tests PROPERTIES LABELS integration)
endif()
