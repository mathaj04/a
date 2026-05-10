#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include "Item.h"
#include "Task.h"

class ISortStrategy {
public:
    virtual ~ISortStrategy() = default;
    virtual void sort(std::vector<std::unique_ptr<Item>>& items) = 0;
};

class SortByName : public ISortStrategy {
public:
    void sort(std::vector<std::unique_ptr<Item>>& items) override {
        std::sort(items.begin(), items.end(), [](const std::unique_ptr<Item>& a, const std::unique_ptr<Item>& b) {
            return a->getName() < b->getName();
        });
    }
};

class SortByDate : public ISortStrategy {
public:
    void sort(std::vector<std::unique_ptr<Item>>& items) override {
        std::sort(items.begin(), items.end(), [](const std::unique_ptr<Item>& a, const std::unique_ptr<Item>& b) {
            return a->getCreatedAt() < b->getCreatedAt();
        });
    }
};

class SortByPriority : public ISortStrategy {
public:
    void sort(std::vector<std::unique_ptr<Item>>& items) override {
        std::sort(items.begin(), items.end(), [](const std::unique_ptr<Item>& a, const std::unique_ptr<Item>& b) {
            auto taskA = dynamic_cast<Task*>(a.get());
            auto taskB = dynamic_cast<Task*>(b.get());
            
            if (taskA && taskB) return taskA->getPriority() > taskB->getPriority();
            if (taskA) return true;
            if (taskB) return false;
            return false;
        });
    }
};
