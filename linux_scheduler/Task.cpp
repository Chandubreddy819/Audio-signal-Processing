#include "Task.h"

Task::Task(int id, int priority, std::string name, TaskFunction func)
    : id(id), priority(priority), name(name), func(func) {}

int Task::getId() const {
    return id;
}

int Task::getPriority() const {
    return priority;
}

std::string Task::getName() const {
    return name;
}

void Task::execute() const {
    if (func) {
        func();
    }
}

// For priority queue, we want the task with HIGHER priority to be at the top.
// std::priority_queue uses < to order elements. It considers the largest element as the top.
// So if A < B, B is "larger" and goes to top.
// We want higher priority to go to top.
// So if this.priority < other.priority, then other is "larger".
bool Task::operator<(const Task& other) const {
    return priority < other.priority;
}
