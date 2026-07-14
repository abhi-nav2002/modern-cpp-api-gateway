#include <chrono>
#include <future>
#include <iostream>
#include <random>
#include <vector>

#include "../include/Gateway.h"
#include "../include/ThreadPool.h"
#include "../include/Logger.h"

using namespace std;
using namespace chrono;

int main()
{
    Logger::setLevel(
    LogLevel::NONE);
    constexpr int REQUEST_COUNT = 100000;
    constexpr size_t THREAD_COUNT = 8;

    Gateway gateway(
        100,
        100000,
        100000);

    ThreadPool threadPool(
        THREAD_COUNT);

    gateway.addRoute(
        HttpMethod::GET,
        "/health",
        [](const HttpRequest&)
        {
            HttpResponse response;
            response.setStatus(200);
            response.setBody("Healthy");

            return response;
        });

    gateway.addRoute(
        HttpMethod::GET,
        "/users",
        [](const HttpRequest&)
        {
            HttpResponse response;
            response.setStatus(200);
            response.setBody("Users");

            return response;
        });

    vector<string> paths =
    {
        "/health",
        "/users"
    };

    mt19937 generator(42);

    uniform_int_distribution<int> distribution(
        0,
        static_cast<int>(paths.size()) - 1);

    vector<future<void>> futures;

    futures.reserve(REQUEST_COUNT);

    auto start =
        high_resolution_clock::now();

    for (int i = 0; i < REQUEST_COUNT; i++)
    {
        string path =
            paths[distribution(generator)];

        futures.emplace_back(
            threadPool.enqueue(
                [&gateway, path, i]()
                {
                    HttpRequest request(
                        HttpMethod::GET,
                        path);

                    gateway.processRequest(
                        "Client" + to_string(i % 50),
                        request);
                }));
    }

    for (auto& future : futures)
    {
        future.get();
    }

    auto end =
        high_resolution_clock::now();

    auto duration =
        duration_cast<milliseconds>(
            end - start);

    cout << "\n=====================================\n";

    cout << "Mini API Gateway Benchmark\n";

    cout << "=====================================\n\n";

    cout << "Requests : "
         << REQUEST_COUNT
         << endl;

    cout << "Worker Threads : "
         << THREAD_COUNT
         << endl;

    cout << "Execution Time : "
         << duration.count()
         << " ms\n";

    double throughput =
        duration.count() == 0
            ? REQUEST_COUNT
            : REQUEST_COUNT /
                  (duration.count() / 1000.0);

    cout << "Throughput : "
         << throughput
         << " req/sec\n\n";

    gateway.printMetrics();

    return 0;
}