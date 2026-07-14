cmake_minimum_required(VERSION 3.20)

project(ApiGateway)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================
# Core Library
# ============================================

add_library(
    ApiGatewayCore

    src/LruCache.cpp
    src/TokenBucketRateLimiter.cpp
    src/MetricsCollector.cpp
    src/ThreadPool.cpp
    src/HttpRequest.cpp
    src/HttpResponse.cpp
    src/Router.cpp
    src/Gateway.cpp
    src/HttpParser.cpp
    src/HttpSerializer.cpp
    src/Logger.cpp
)

target_include_directories(
    ApiGatewayCore
    PUBLIC
        include
)

# ============================================
# Demo Application
# ============================================

add_executable(
    ApiGateway
    src/main.cpp
)

target_link_libraries(
    ApiGateway
    PRIVATE
        ApiGatewayCore
)

# ============================================
# Benchmark
# ============================================

add_executable(
    GatewayBenchmark
    benchmarks/GatewayBenchmark.cpp
)

target_link_libraries(
    GatewayBenchmark
    PRIVATE
        ApiGatewayCore
)
# ============================================
# Tests
# ============================================
add_executable(
    ApiGatewayTests
    tests/AllTests.cpp
)

target_link_libraries(
    ApiGatewayTests
    PRIVATE
        ApiGatewayCore
)