#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "Task.h"
#include <queue>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>

class Scheduler {
public:
    Scheduler();
    ~Scheduler();

    void addTask(const Task& task);
    void start();
    void stop();

private:
    void workerThread();

    std::priority_queue<Task> taskQueue;
    std::mutex queueMutex;
    std::condition_variable cv;
    std::atomic<bool> running;
    std::thread worker;
};

#endif // SCHEDULER_H
