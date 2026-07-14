# 🚀 Modern C++ API Gateway

A modular **API Gateway** built in **Modern C++20** to demonstrate backend system design concepts including request routing, caching, rate limiting, multithreading, benchmarking, logging, and metrics collection.

This project was developed to strengthen systems programming and backend engineering skills while following clean architecture and modern C++ practices.

---

## ✨ Features

- HTTP Request & Response abstraction
- Request Routing
- LRU Cache (O(1) lookup and eviction)
- Token Bucket Rate Limiter
- Custom Thread Pool
- Metrics Collection
- Configurable Logger
- HTTP Parser & Serializer
- Multithreaded Benchmark
- Unit Tests
- CMake Build System

---

## 🏗️ Architecture

```
                    Client
                      │
                      ▼
             Gateway::processRequest()
                      │
              Metrics Collector
                      │
                      ▼
             Rate Limiter Check
              │              │
      Rejected (429)     Allowed
              │              │
              ▼              ▼
        Logger + Metrics  LRU Cache Lookup
                             │
                     ┌───────┴────────┐
                     │                │
                 Cache Hit       Cache Miss
                     │                │
                     │            Router
                     │                │
                     │          Route Handler
                     │                │
                     └────────┬───────┘
                              ▼
                        HttpResponse
                              │
                  Cache Success (200 OK)
                              │
                              ▼
                       Logger + Metrics
                              │
                              ▼
                           Response
                    
```

---

## 🔄 Request Flow

Every request follows this pipeline:

1. Request enters the **Gateway**.
2. Metrics collector records the request.
3. Token Bucket Rate Limiter validates the client.
4. LRU Cache is checked for a cached response.
5. On a cache miss, the Router dispatches the request to the appropriate handler.
6. Successful responses are stored in the cache.
7. Logger records the operation.
8. Response is returned to the client.

---

## 📦 Components

### Gateway
The central request processing pipeline that coordinates all other components.

Responsibilities:
- Request validation
- Rate limiting
- Cache lookup
- Route dispatching
- Metrics collection
- Logging

---

### Router
Maps an `(HTTP Method, Path)` pair to a request handler using an `unordered_map`.

Example:

```
GET /health
```

↓

```
Health Handler
```

---

### LRU Cache

Stores successful responses to improve performance.

**Data Structures Used**
- Doubly Linked List
- Hash Map (`unordered_map`)

Operations:
- O(1) Lookup
- O(1) Insert
- O(1) Eviction

---

### Token Bucket Rate Limiter

Controls request rate for each client.

Supports:
- Configurable bucket capacity
- Configurable refill rate
- HTTP 429 (Too Many Requests)

---

### Thread Pool

A custom thread pool built using:

- `std::thread`
- `std::mutex`
- `std::condition_variable`
- `std::future`
- `std::packaged_task`

Instead of creating a new thread for every request, worker threads continuously process queued tasks. This significantly reduces thread creation overhead and is used by the benchmark to simulate concurrent client requests.

---

### Metrics Collector

Tracks:

- Total Requests
- Allowed Requests
- Rate Limited Requests
- Cache Hits
- Cache Misses

---

### Logger

Supports configurable log levels:

- INFO
- WARNING
- ERROR
- NONE

Logging can be disabled during benchmarking to obtain accurate performance measurements.

---

## 📊 Benchmark

The benchmark simulates concurrent requests by submitting tasks to the custom Thread Pool.

Example Output:

```
Mini API Gateway Benchmark

Requests : 100000
Worker Threads : 8

Execution Time : 41 ms
Throughput : 2439024 req/sec
```

---

## ✅ Unit Tests

The project includes tests for:

- LRU Cache
- Router
- Rate Limiter
- Gateway

Run:

```bash
./ApiGatewayTests
```

---

## 📂 Project Structure

```
ApiGateway
│
├── benchmarks
├── include
├── src
├── tests
│
├── CMakeLists.txt
├── README.md
├── LICENSE
└── .gitignore
```

---

## ⚙️ Build

```bash
mkdir build
cd build

cmake ..
cmake --build .
```

---

## ▶️ Run

### Demo (screenshots/demo.png)

```bash
./ApiGateway
```

Demonstrates:

- Request Routing
- Cache Hits & Misses
- Logging
- Metrics Collection

---

### Benchmark (screenshots/benchmark.png)


```bash
./GatewayBenchmark
```

Measures:

- Execution Time
- Throughput
- Concurrent Request Processing

---

### Tests

```bash
./ApiGatewayTests
```

Verifies the correctness of the core components.

---

## 💡 Design Decisions

- **LRU Cache** provides constant-time lookup and eviction.
- **Token Bucket** is a widely used algorithm for API rate limiting.
- **Thread Pool** avoids repeated thread creation and improves scalability.
- **Router** uses hash-based lookup for efficient request dispatching.
- **Metrics & Logging** improve observability and debugging.
- **CMake** provides a clean and portable build system.

---

## 🚀 Future Improvements

- Reverse Proxy
- JWT Authentication
- Redis Integration
- Async Networking (Boost.Asio)
- Docker Support
- Prometheus Metrics

---

## 🛠️ Technologies Used

- Modern C++20
- STL
- CMake
- Multithreading
- Futures
- Mutex
- Atomics
- Condition Variables

---

## 👨‍💻 Author

**Abhinav Agrawal**
