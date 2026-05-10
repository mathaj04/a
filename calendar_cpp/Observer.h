#pragma once
#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void update(const std::string& message) = 0;
};

class ConsoleLogger : public IObserver {
public:
    void update(const std::string& message) override {
        std::cout << "[LOG] " << message << "\n";
    }
};

class StatisticsTracker : public IObserver {
private:
    int itemsAdded = 0;
    int itemsRemoved = 0;
    int itemsCompleted = 0;
public:
    void update(const std::string& message) override {
        if (message.find("added") != std::string::npos) itemsAdded++;
        else if (message.find("removed") != std::string::npos) itemsRemoved++;
        else if (message.find("completed") != std::string::npos) itemsCompleted++;
    }
    void printStats() const {
        std::cout << "--- Stats ---\nAdded: " << itemsAdded 
                  << "\nRemoved: " << itemsRemoved 
                  << "\nCompleted: " << itemsCompleted << "\n-------------\n";
    }
};
