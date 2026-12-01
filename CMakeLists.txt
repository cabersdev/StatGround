cmake_minimum_required(VERSION 3.20)
project(statground VERSION 0.1.0 LANGUAGES C)

# Standard C11
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)          # No GNU extensions

# Warning and hardening
add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -O2)
# for debug: -g -fsanitize=address,undefined

# Dependencies
find_package(GSL REQUIRED)            # GSL::gsl
find_package(cJSON REQUIRED)          # cjson

# Sources
file(GLOB_RECURSE STATGROUND_SOURCES CONFIGURE_DEPENDS
     "src/*.c")

# Library
add_library(statground SHARED ${STATGROUND_SOURCES})
target_include_directories(statground PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(statground
    PRIVATE GSL::gsl cjson
    PUBLIC  m
)

# CLI
add_executable(statground-run tools/statground-run.c)
target_link_libraries(statground-run PRIVATE statground)

add_executable(statground-eval tools/statground-eval.c)
target_link_libraries(statground-eval PRIVATE statground)

# Test (Unity via FetchContent)
enable_testing()
add_subdirectory(tests)

# Install
include(GNUInstallDirs)
install(TARGETS statground LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(TARGETS statground-run statground-eval RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})