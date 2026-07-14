#include "../include/ThreadPool.h"

#include <chrono>
#include <iostream>
#include <vector>

using namespace std;

int square(int x)
{
    this_thread::sleep_for(chrono::milliseconds(500));
    return x * x;
}

void runThreadPoolTests()
{
    cout << "=====================================\n";
    cout << "Running ThreadPool Tests\n";
    cout << "=====================================\n\n";

    ThreadPool pool(4);

    vector<future<int>> futures;

    auto start = chrono::high_resolution_clock::now();

    for (int i = 1; i <= 8; i++)
    {
        futures.push_back(pool.enqueue(square, i));
    }

    cout << "Results:\n";

    for (auto& future : futures)
    {
        cout << future.get() << " ";
    }

    cout << "\n";

    auto end = chrono::high_resolution_clock::now();

    auto duration =
        chrono::duration_cast<chrono::milliseconds>(end - start);

    cout << "\nExecution Time : "
         << duration.count()
         << " ms\n";
}