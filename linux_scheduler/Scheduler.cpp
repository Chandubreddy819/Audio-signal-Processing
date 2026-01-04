#include "Scheduler.h"
#include <iostream>

Scheduler::Scheduler() : running(false) {}

Scheduler::~Scheduler() {
    stop();
}

void Scheduler::addTask(const Task& task) {
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.push(task);
        std::cout << "[Scheduler] Added Task ID: " << task.getId()
                  << " Priority: " << task.getPriority()
                  << " Name: " << task.getName() << std::endl;
    }
    cv.notify_one();
}

void Scheduler::start() {
    running = true;
    worker = std::thread(&Scheduler::workerThread, this);
    std::cout << "[Scheduler] Started." << std::endl;
}

void Scheduler::stop() {
    if (running) {
        running = false;
        cv.notify_all();
        if (worker.joinable()) {
            worker.join();
        }
        std::cout << "[Scheduler] Stopped." << std::endl;
    }
}

void Scheduler::workerThread() {
    while (running) {
        Task currentTask(0, 0, "", nullptr);
        {
            std::unique_lock<std::mutex> lock(queueMutex);
            cv.wait(lock, [this] { return !taskQueue.empty() || !running; });

            if (!running && taskQueue.empty()) {
                return;
            }

            if (!taskQueue.empty()) {
                currentTask = taskQueue.top();
                taskQueue.pop();
            }
        }

        if (currentTask.getId() != 0) { // Valid task
            std::cout << "[Scheduler] Executing Task ID: " << currentTask.getId() << std::endl;
            currentTask.execute();
            std::cout << "[Scheduler] Finished Task ID: " << currentTask.getId() << std::endl;
        }
    }
}
