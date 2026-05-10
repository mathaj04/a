#pragma once
#include "Item.h"

class Task : public Item {
private:
    std::string description;
    int priority;
    std::string deadline;
    std::string category;
    std::string assignedUser;
    bool completed;
public:
    Task(int id, const std::string& name, const std::string& createdAt,
         const std::string& description, int priority, const std::string& deadline,
         const std::string& category, const std::string& assignedUser)
        : Item(id, name, createdAt), description(description), priority(priority),
          deadline(deadline), category(category), assignedUser(assignedUser), completed(false) {}

    void markCompleted() { completed = true; }
    int getPriority() const { return priority; }
    
    void display() const override {
        std::cout << "[Task] ID: " << id << " | " << name 
                  << " | Prio: " << priority 
                  << " | Status: " << (completed ? "Done" : "Pending") 
                  << "\n  Desc: " << description 
                  << "\n  Deadline: " << deadline << "\n";
    }
    
    std::string getType() const override { return "task"; }
};
