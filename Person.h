//класс человека
#pragma once
#include <string>

class Person {
protected:
    std::string name;
    int id;

public:
    Person(const std::string& n, int i) : name(n), id(i) {}
    virtual ~Person() = default;

    virtual void display() const = 0;
    virtual std::string getType() const = 0;

    std::string getName() const { return name; }
    int getId() const { return id; }
};

