cmake_minimum_required(VERSION 3.20)

project(lab4_celestial_bodies LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MSVC)
    set(LAB_WARNINGS /W4 /utf-8)
else()
    set(LAB_WARNINGS -Wall -Wextra -Wpedantic)
endif()

# ASan удобно включить на Linux/macOS. На Windows MinGW runtime ASan
# может отсутствовать, поэтому по умолчанию там выключен.
if(WIN32)
    set(LAB4_ASAN_DEFAULT OFF)
else()
    set(LAB4_ASAN_DEFAULT ON)
endif()

option(LAB4_ENABLE_ASAN "Build with AddressSanitizer" ${LAB4_ASAN_DEFAULT})

set(LAB_SANITIZER_COMPILE "")
set(LAB_SANITIZER_LINK "")

if(LAB4_ENABLE_ASAN)
    if(MSVC)
        set(LAB_SANITIZER_COMPILE /fsanitize=address)
        set(LAB_SANITIZER_LINK /fsanitize=address)
    else()
        set(LAB_SANITIZER_COMPILE -fsanitize=address -fno-omit-frame-pointer)
        set(LAB_SANITIZER_LINK -fsanitize=address)
    endif()
endif()

add_library(lab4_core STATIC
    src/celestial_body.cpp
    src/collection.cpp
)

target_include_directories(lab4_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(lab4_core PRIVATE
    ${LAB_WARNINGS}
    ${LAB_SANITIZER_COMPILE}
)

add_executable(lab4 src/main.cpp)
target_link_libraries(lab4 PRIVATE lab4_core)
target_compile_options(lab4 PRIVATE
    ${LAB_WARNINGS}
    ${LAB_SANITIZER_COMPILE}
)
if(LAB4_ENABLE_ASAN)
    target_link_options(lab4 PRIVATE ${LAB_SANITIZER_LINK})
endif()

include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz
    URL_HASH SHA256=8ad598c73ad796e0d8280b082cebd82a630d73e73cd3c70057938a6501bba5d7
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(lab4_tests tests/test_lab4.cpp)
target_link_libraries(lab4_tests PRIVATE lab4_core GTest::gtest_main)
target_compile_options(lab4_tests PRIVATE
    ${LAB_WARNINGS}
    ${LAB_SANITIZER_COMPILE}
)
if(LAB4_ENABLE_ASAN)
    target_link_options(lab4_tests PRIVATE ${LAB_SANITIZER_LINK})
endif()

include(GoogleTest)
gtest_discover_tests(lab4_tests)
