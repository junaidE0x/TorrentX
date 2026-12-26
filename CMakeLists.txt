
cmake_minimum_required(VERSION 3.20)

project(TorrentX
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Bencode library
add_library(bencode
    src/bencode/bencode.cpp
    src/bencode/decode.cpp
)

target_include_directories(bencode
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Main application
add_executable(torrentx
    src/main.cpp
)

target_link_libraries(torrentx
    PRIVATE bencode
)

# Fuzzing executable
add_executable(fuzz_bencode
    tests/fuzz/mutation_fuzz.cpp
)

target_link_libraries(fuzz_bencode
    PRIVATE bencode
)

# Testing
include(CTest)

if(BUILD_TESTING)

    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.16.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)

    add_executable(encoder_tests
        tests/unit/encoder_test.cpp
    )

    target_link_libraries(encoder_tests
        PRIVATE
        bencode
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(encoder_tests)

endif()
