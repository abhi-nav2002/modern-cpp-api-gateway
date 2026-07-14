#include "../include/ThreadPool.h"

using namespace std;

ThreadPool::ThreadPool(size_t threadCount)
    : stop_(false)
{
    for (size_t i = 0; i < threadCount; ++i)
    {
        workers_.emplace_back(&ThreadPool::worker, this);
    }
}

ThreadPool::~ThreadPool()
{
    {
        lock_guard<mutex> lock(mutex_);
        stop_ = true;
    }

    condition_.notify_all();

    for (thread& worker : workers_)
    {
        if (worker.joinable())
        {
            worker.join();
        }
    }
}

void ThreadPool::worker()
{
    while (true)
    {
        function<void()> task;

        {
            unique_lock<mutex> lock(mutex_);

            condition_.wait(lock,
                [this]()
                {
                    return stop_ || !tasks_.empty();
                });

            if (stop_ && tasks_.empty())
            {
                return;
            }

            task = move(tasks_.front());
            tasks_.pop();
        }

        task();
    }
}