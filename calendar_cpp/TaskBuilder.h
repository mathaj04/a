#pragma once
#include <memory>
#include <string>
#include <stdexcept>
#include "Task.h"
#include "TimeUtils.h"
#include "Calendar.h"

class TaskBuilder {
private:
    std::string name;
    std::string description;
    int priority = 1;
    std::string deadline;
    std::string category;
    std::string assignedUser;

public:
    TaskBuilder& setName(const std::string& n) { name = n; return *this; }
    TaskBuilder& setDescription(const std::string& d) { description = d; return *this; }
    TaskBuilder& setPriority(int p) { priority = p; return *this; }
    TaskBuilder& setDeadline(const std::string& d) { deadline = d; return *this; }
    TaskBuilder& setCategory(const std::string& c) { category = c; return *this; }
    TaskBuilder& setAssignedUser(const std::string& u) { assignedUser = u; return *this; }

    std::unique_ptr<Task> build() {
        if (name.empty()) {
            throw std::runtime_error("Name is required to build a Task.");
        }
        int id = Calendar::getInstance().getNextId();
        return std::make_unique<Task>(id, name, TimeUtils::getCurrentTimeStr(), 
                                      description, priority, deadline, category, assignedUser);
    }
};
