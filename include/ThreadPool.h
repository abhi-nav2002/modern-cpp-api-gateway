/*#pragma once

#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

class ThreadPool
{
private:
    std::vector<std::thread> workers_;

    std::queue<std::function<void()>> tasks_;

    std::mutex mutex_;

    std::condition_variable condition_;

    bool stop_;

    void worker();

public:
    explicit ThreadPool(size_t numberOfThreads);

    ~ThreadPool();

    void enqueue(std::function<void()> task);
};*/
#pragma once

#include <condition_variable>
#include <functional>
#include <future>
#include <mutex>
#include <queue>
#include <thread>
#include <type_traits>
#include <vector>

using namespace std;

class ThreadPool
{
public:
    explicit ThreadPool(size_t threadCount);

    ~ThreadPool();

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    template<typename Function, typename... Args>
    auto enqueue(Function&& function, Args&&... args)
        -> future<invoke_result_t<Function, Args...>>;

private:
    void worker();

private:
    vector<thread> workers_;

    queue<function<void()>> tasks_;

    mutex mutex_;

    condition_variable condition_;

    bool stop_;
};

template<typename Function, typename... Args>
auto ThreadPool::enqueue(Function&& function, Args&&... args)
    -> future<invoke_result_t<Function, Args...>>
{
    using ReturnType = invoke_result_t<Function, Args...>;

    auto task =
        make_shared<packaged_task<ReturnType()>>(
            bind(
                forward<Function>(function),
                forward<Args>(args)...));

    future<ReturnType> result = task->get_future();

    {
        lock_guard<mutex> lock(mutex_);

        if (stop_)
        {
            throw runtime_error("Cannot enqueue task on stopped ThreadPool.");
        }

        tasks_.emplace(
            [task]()
            {
                (*task)();
            });
    }

    condition_.notify_one();

    return result;
}