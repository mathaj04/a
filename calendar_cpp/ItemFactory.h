#pragma once
#include <memory>
#include <string>
#include "Item.h"
#include "Event.h"
#include "TimeUtils.h"
#include "Calendar.h"

class ItemFactory {
public:
    static std::unique_ptr<Item> createEvent(const std::string& name, const std::string& startDateTime, 
                                             const std::string& endDateTime, const std::string& location) {
        int id = Calendar::getInstance().getNextId();
        return std::make_unique<Event>(id, name, TimeUtils::getCurrentTimeStr(), startDateTime, endDateTime, location);
    }
};
