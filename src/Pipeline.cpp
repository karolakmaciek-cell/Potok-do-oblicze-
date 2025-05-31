
#include "Pipeline.h"
#include <iostream> 
#include <stdexcept>

Pipeline::Pipeline(size_t numThreads)
    : stopFlag(false), running(false)
{
    workers.reserve(numThreads);
    std::cout << "Pipeline constructor: Initialized with " << numThreads << " threads." << std::endl;
}

Pipeline::~Pipeline()
{
    stop();
}

void Pipeline::start()
{
    if (running)
    {
        std::cout << "Pipeline::start(): Already running." << std::endl;
        return;
    }
    running = true;
    std::cout << "Pipeline::start(): Starting " << workers.capacity() << " worker threads." << std::endl;

    for (size_t i = 0; i < workers.capacity(); ++i)
    {
        workers.emplace_back(&Pipeline::workerThreadLoop, this);
    }
    std::cout << "Pipeline::start(): Worker threads launched." << std::endl;
}

void Pipeline::stop()
{
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        stopFlag = true;
    }
    cv.notify_all();

    for (auto &worker : workers)
    {
        if (worker.joinable())
            worker.join();
    }

    workers.clear();
    running = false;
    std::cout << "Pipeline::stop(): Pipeline stopped and threads joined." << std::endl;
}

void Pipeline::addTask(std::function<void()> task)
{
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.push(std::move(task));
        std::cout << "Pipeline::addTask(): Task added. Queue size: " << taskQueue.size() << std::endl;
    }
    cv.notify_one();
}

size_t Pipeline::getWorkerCount() const
{ // DODANE
    return workers.capacity();
}

void Pipeline::workerThreadLoop()
{
    std::cout << "Pipeline workerThreadLoop: Worker thread started." << std::endl;

    while (true)
    {
        std::function<void()> task_func;

        {
            std::unique_lock<std::mutex> lock(queueMutex);
            cv.wait(lock, [this]
                    { return stopFlag || !taskQueue.empty(); });

            if (stopFlag && taskQueue.empty())
            {
                std::cout << "Pipeline workerThreadLoop: Stopping (stopFlag set and queue empty)." << std::endl;
                return;
            }

            task_func = std::move(taskQueue.front());
            taskQueue.pop();
            std::cout << "Pipeline workerThreadLoop: Task dequeued. Remaining tasks: " << taskQueue.size() << std::endl;
        }

        try
        {
            std::cout << "Pipeline workerThreadLoop: Executing task..." << std::endl;
            task_func();
            std::cout << "Pipeline workerThreadLoop: Task executed successfully." << std::endl;
        }
        catch (const std::exception &e)
        {
            std::cerr << "Pipeline worker caught unhandled exception: " << e.what() << std::endl;
        }
    }
}