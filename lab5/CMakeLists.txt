cmake_minimum_required(VERSION 3.20)

project(lab5_search_tree LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MSVC)
    set(LAB_WARNINGS /W4 /utf-8)
else()
    set(LAB_WARNINGS -Wall -Wextra -Wpedantic)
endif()

if(WIN32)
    set(LAB5_ASAN_DEFAULT OFF)
else()
    set(LAB5_ASAN_DEFAULT ON)
endif()

option(LAB5_ENABLE_ASAN "Build with AddressSanitizer" ${LAB5_ASAN_DEFAULT})

set(LAB_SANITIZER_COMPILE "")
set(LAB_SANITIZER_LINK "")

if(LAB5_ENABLE_ASAN)
    if(MSVC)
        set(LAB_SANITIZER_COMPILE /fsanitize=address)
        set(LAB_SANITIZER_LINK /fsanitize=address)
    else()
        set(LAB_SANITIZER_COMPILE -fsanitize=address -fno-omit-frame-pointer)
        set(LAB_SANITIZER_LINK -fsanitize=address)
    endif()
endif()

add_library(lab5_core STATIC
    src/product.cpp
    src/criterion.cpp
    src/selection.cpp
    src/tree.cpp
)

target_include_directories(lab5_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(lab5_core PRIVATE
    ${LAB_WARNINGS}
    ${LAB_SANITIZER_COMPILE}
)

add_executable(lab5 src/main.cpp)
target_link_libraries(lab5 PRIVATE lab5_core)
target_compile_options(lab5 PRIVATE
    ${LAB_WARNINGS}
    ${LAB_SANITIZER_COMPILE}
)

if(LAB5_ENABLE_ASAN)
    target_link_options(lab5 PRIVATE ${LAB_SANITIZER_LINK})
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

add_executable(lab5_tests tests/test_lab5.cpp)
target_link_libraries(lab5_tests PRIVATE lab5_core GTest::gtest_main)
target_compile_options(lab5_tests PRIVATE
    ${LAB_WARNINGS}
    ${LAB_SANITIZER_COMPILE}
)
if(LAB5_ENABLE_ASAN)
    target_link_options(lab5_tests PRIVATE ${LAB_SANITIZER_LINK})
endif()

include(GoogleTest)
gtest_discover_tests(lab5_tests)
