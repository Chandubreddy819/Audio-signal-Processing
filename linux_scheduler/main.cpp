#include "Scheduler.h"
#include <iostream>
#include <chrono>
#include <random>

// Simulate some work
void work(int durationMs) {
    std::this_thread::sleep_for(std::chrono::milliseconds(durationMs));
}

int main() {
    Scheduler scheduler;
    scheduler.start();

    // Producer simulation: Adding tasks dynamically
    // We will add tasks with different priorities and durations

    // Seed for random number generation
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> priorityDist(1, 10);
    std::uniform_int_distribution<> durationDist(100, 500);

    for (int i = 1; i <= 5; ++i) {
        int priority = priorityDist(gen);
        int duration = durationDist(gen);

        std::string name = "Task_" + std::to_string(i);

        Task t(i, priority, name, [i, duration, priority]() {
            std::cout << "  -> Running Task " << i << " (Priority: " << priority << ") for " << duration << "ms" << std::endl;
            work(duration);
        });

        scheduler.addTask(t);

        // Simulate dynamic arrival
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    std::cout << "[Main] Added initial batch of tasks." << std::endl;

    // Add a high priority task late
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::cout << "[Main] Adding a high priority urgent task!" << std::endl;

    Task urgentTask(99, 20, "UrgentTask", []() {
        std::cout << "  -> !!! Running URGENT Task (Priority: 20) !!!" << std::endl;
        work(200);
    });
    scheduler.addTask(urgentTask);

    // Allow time for tasks to finish
    std::this_thread::sleep_for(std::chrono::seconds(5));

    scheduler.stop();
    return 0;
}
