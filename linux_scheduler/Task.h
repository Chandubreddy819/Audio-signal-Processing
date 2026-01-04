#ifndef TASK_H
#define TASK_H

#include <functional>
#include <iostream>
#include <string>

// Task priority: Higher value means higher priority
using TaskFunction = std::function<void()>;

class Task {
public:
    Task(int id, int priority, std::string name, TaskFunction func);

    int getId() const;
    int getPriority() const;
    std::string getName() const;
    void execute() const;

    // Overload < operator for priority queue (max-heap behavior for priority)
    bool operator<(const Task& other) const;

private:
    int id;
    int priority;
    std::string name;
    TaskFunction func;
};

#endif // TASK_H
