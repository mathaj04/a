#include <iostream>
#include <memory>
#include "Calendar.h"
#include "TaskBuilder.h"
#include "ItemFactory.h"
#include "Observer.h"

void displayMenu() {
    std::cout << "\n=== Calendar Menu ===\n";
    std::cout << "1. Add Task\n";
    std::cout << "2. Add Event\n";
    std::cout << "3. Remove Item\n";
    std::cout << "4. Mark Task Completed\n";
    std::cout << "5. Display All\n";
    std::cout << "6. Sort Items\n";
    std::cout << "7. Iterate Tasks/Events\n";
    std::cout << "8. Exit\n";
    std::cout << "Choose option: ";
}

int main() {
    Calendar& cal = Calendar::getInstance();
    auto logger = std::make_shared<ConsoleLogger>();
    auto stats = std::make_shared<StatisticsTracker>();
    cal.attach(logger);
    cal.attach(stats);

    cal.addItem(TaskBuilder().setName("Learn C++").setDescription("Design Patterns").setPriority(5).build());
    cal.addItem(ItemFactory::createEvent("Meeting", "2026-05-10 10:00", "2026-05-10 11:00", "Office"));

    int choice = 0;
    while (choice != 8) {
        displayMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            std::string name, desc;
            int prio;
            std::cout << "Name: "; std::cin >> std::ws; std::getline(std::cin, name);
            std::cout << "Desc: "; std::getline(std::cin, desc);
            std::cout << "Priority (1-5): "; std::cin >> prio;
            try {
                cal.addItem(TaskBuilder().setName(name).setDescription(desc).setPriority(prio).build());
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
        } else if (choice == 2) {
            std::string name, start, end, loc;
            std::cout << "Name: "; std::cin >> std::ws; std::getline(std::cin, name);
            std::cout << "Start (YYYY-MM-DD HH:MM): "; std::getline(std::cin, start);
            std::cout << "End: "; std::getline(std::cin, end);
            std::cout << "Location: "; std::getline(std::cin, loc);
            cal.addItem(ItemFactory::createEvent(name, start, end, loc));
        } else if (choice == 3) {
            int id;
            std::cout << "ID to remove: "; std::cin >> id;
            cal.removeItem(id);
        } else if (choice == 4) {
            int id;
            std::cout << "Task ID to complete: "; std::cin >> id;
            cal.markTaskCompleted(id);
        } else if (choice == 5) {
            cal.displayAll();
        } else if (choice == 6) {
            std::cout << "1. By Name\n2. By Date\n3. By Priority\nChoose: ";
            int s; std::cin >> s;
            if (s == 1) cal.setSortStrategy(std::make_unique<SortByName>());
            else if (s == 2) cal.setSortStrategy(std::make_unique<SortByDate>());
            else if (s == 3) cal.setSortStrategy(std::make_unique<SortByPriority>());
            cal.sortItems();
            cal.displayAll();
        } else if (choice == 7) {
            std::cout << "1. Tasks\n2. Events\nChoose: ";
            int t; std::cin >> t;
            std::unique_ptr<IIterator<Item>> it = (t == 1) ? cal.createTaskIterator() : cal.createEventIterator();
            std::cout << "\n--- Iteration Result ---\n";
            while (it->hasNext()) {
                it->next()->display();
            }
        }
    }

    stats->printStats();
    return 0;
}
