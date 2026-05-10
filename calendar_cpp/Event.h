#pragma once
#include "Item.h"

class Event : public Item {
private:
    std::string startDateTime;
    std::string endDateTime;
    std::string location;
public:
    Event(int id, const std::string& name, const std::string& createdAt,
          const std::string& startDateTime, const std::string& endDateTime,
          const std::string& location)
        : Item(id, name, createdAt), startDateTime(startDateTime),
          endDateTime(endDateTime), location(location) {}

    void display() const override {
        std::cout << "[Event] ID: " << id << " | " << name 
                  << "\n  Start: " << startDateTime 
                  << " | End: " << endDateTime 
                  << "\n  Location: " << location << "\n";
    }

    std::string getType() const override { return "event"; }
};
