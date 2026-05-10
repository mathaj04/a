#pragma once
#include <vector>
#include <memory>
#include "Item.h"

template<typename T>
class IIterator {
public:
    virtual ~IIterator() = default;
    virtual bool hasNext() const = 0;
    virtual T* next() = 0;
    virtual void reset() = 0;
};

class CalendarIterator : public IIterator<Item> {
private:
    const std::vector<std::unique_ptr<Item>>& items;
    size_t currentIndex;
public:
    CalendarIterator(const std::vector<std::unique_ptr<Item>>& items) : items(items), currentIndex(0) {}
    
    bool hasNext() const override { return currentIndex < items.size(); }
    
    Item* next() override {
        return hasNext() ? items[currentIndex++].get() : nullptr;
    }
    
    void reset() override { currentIndex = 0; }
};

class TypeIterator : public IIterator<Item> {
private:
    const std::vector<std::unique_ptr<Item>>& items;
    size_t currentIndex;
    std::string type;

    void advanceToNextType() {
        while (currentIndex < items.size() && items[currentIndex]->getType() != type) {
            currentIndex++;
        }
    }
public:
    TypeIterator(const std::vector<std::unique_ptr<Item>>& items, const std::string& type) 
        : items(items), currentIndex(0), type(type) {
        advanceToNextType();
    }
    
    bool hasNext() const override { return currentIndex < items.size(); }
    
    Item* next() override {
        if (!hasNext()) return nullptr;
        Item* item = items[currentIndex++].get();
        advanceToNextType();
        return item;
    }
    
    void reset() override { 
        currentIndex = 0; 
        advanceToNextType();
    }
};
