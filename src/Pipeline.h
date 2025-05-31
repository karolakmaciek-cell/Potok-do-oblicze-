#ifndef PIPELINE_H
#define PIPELINE_H

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>

class Pipeline
{
public:
    Pipeline(size_t numThreads);
    ~Pipeline();

    void start();
    void stop();
    void addTask(std::function<void()> task);
    size_t getWorkerCount() const; 

private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> taskQueue;
    std::mutex queueMutex;
    std::condition_variable cv;
    bool stopFlag;
    bool running;

    void workerThreadLoop();
};

#endif 