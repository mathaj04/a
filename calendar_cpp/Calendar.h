#pragma once
#include <vector>
#include <memory>
#include "Item.h"
#include "Observer.h"
#include "SortStrategy.h"
#include "CalendarIterator.h"
#include "Task.h"
#include "Event.h"

class Calendar {
private:
    std::vector<std::unique_ptr<Item>> items;
    std::vector<std::shared_ptr<IObserver>> observers;
    std::unique_ptr<ISortStrategy> sortStrategy;
    int nextId = 1;

    Calendar() : sortStrategy(std::make_unique<SortByName>()) {}

    void notifyObservers(const std::string& message) {
        for (auto& obs : observers) {
            obs->update(message);
        }
    }

public:
    Calendar(const Calendar&) = delete;
    Calendar& operator=(const Calendar&) = delete;

    static Calendar& getInstance() {
        static Calendar instance;
        return instance;
    }

    void attach(std::shared_ptr<IObserver> observer) {
        observers.push_back(observer);
    }

    int getNextId() { return nextId++; }

    void addItem(std::unique_ptr<Item> item) {
        if (item) {
            std::string name = item->getName();
            items.push_back(std::move(item));
            notifyObservers("Item added: " + name);
        }
    }

    void removeItem(int id) {
        auto it = std::remove_if(items.begin(), items.end(),
                                 [id](const std::unique_ptr<Item>& item) { return item->getId() == id; });
        if (it != items.end()) {
            notifyObservers("Item removed: ID " + std::to_string(id));
            items.erase(it, items.end());
        } else {
            notifyObservers("Item not found for removal: ID " + std::to_string(id));
        }
    }

    void markTaskCompleted(int id) {
        for (auto& item : items) {
            if (item->getId() == id && item->getType() == "task") {
                dynamic_cast<Task*>(item.get())->markCompleted();
                notifyObservers("Task completed: ID " + std::to_string(id));
                return;
            }
        }
        notifyObservers("Task not found or is an event: ID " + std::to_string(id));
    }

    void displayAll() {
        std::cout << "\n--- Calendar Items ---\n";
        for (const auto& item : items) {
            item->display();
            std::cout << "----------------------\n";
        }
    }

    void setSortStrategy(std::unique_ptr<ISortStrategy> strategy) {
        sortStrategy = std::move(strategy);
    }

    void sortItems() {
        if (sortStrategy) {
            sortStrategy->sort(items);
            notifyObservers("Items sorted");
        }
    }

    std::unique_ptr<IIterator<Item>> createIterator() {
        return std::make_unique<CalendarIterator>(items);
    }

    std::unique_ptr<IIterator<Item>> createTaskIterator() {
        return std::make_unique<TypeIterator>(items, "task");
    }

    std::unique_ptr<IIterator<Item>> createEventIterator() {
        return std::make_unique<TypeIterator>(items, "event");
    }
};
