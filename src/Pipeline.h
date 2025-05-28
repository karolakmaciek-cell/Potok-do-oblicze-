#pragma once

#include <queue>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <memory>
#include <atomic>

#include "Operation.h"

class Pipeline {
public:
    explicit Pipeline(size_t numThreads = std::thread::hardware_concurrency());
    ~Pipeline();

    void addTask(const std::shared_ptr<Operation>& operation);
    void start();
    void stop();

private:
    void workerThreadLoop();

    std::queue<std::shared_ptr<Operation>> taskQueue;
    std::vector<std::thread> workers;
    std::mutex queueMutex;
    std::condition_variable cv;
    std::atomic<bool> stopFlag;
    bool running;
};
