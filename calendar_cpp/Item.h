#pragma once
#include <string>
#include <iostream>

class Item {
protected:
    int id;
    std::string name;
    std::string createdAt;
public:
    Item(int id, const std::string& name, const std::string& createdAt) 
        : id(id), name(name), createdAt(createdAt) {}
    virtual ~Item() = default;

    virtual void display() const = 0;
    virtual std::string getType() const = 0;

    int getId() const { return id; }
    std::string getName() const { return name; }
    std::string getCreatedAt() const { return createdAt; }
};
