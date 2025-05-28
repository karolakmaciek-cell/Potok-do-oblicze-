#include "Pipeline.h"
#include <iostream>

Pipeline::Pipeline(size_t numThreads)
    : stopFlag(false), running(false) {
    workers.reserve(numThreads);
}

Pipeline::~Pipeline() {
    stop();
}

void Pipeline::start() {
    if (running) return;
    running = true;

    for (size_t i = 0; i < workers.capacity(); ++i) {
        workers.emplace_back(&Pipeline::workerThreadLoop, this);
    }
}

void Pipeline::stop() {
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        stopFlag = true;
    }
    cv.notify_all();

    for (auto& worker : workers) {
        if (worker.joinable())
            worker.join();
    }

    workers.clear();
    running = false;
}

void Pipeline::addTask(const std::shared_ptr<Operation>& operation) {
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.push(operation);
    }
    cv.notify_one();
}

void Pipeline::workerThreadLoop() {
    while (true) {
        std::shared_ptr<Operation> task;

        {
            std::unique_lock<std::mutex> lock(queueMutex);
            cv.wait(lock, [this] {
                return stopFlag || !taskQueue.empty();
                });

            if (stopFlag && taskQueue.empty())
                return;

            task = taskQueue.front();
            taskQueue.pop();
        }

        try {
            task->execute();
        }
        catch (const std::exception& e) {
            std::cerr << "Operation failed: " << e.what() << std::endl;
        }
    }
}
