#pragma once
#include "Person.h"
#include "IDArray.h"
#include <string>

class Teacher : public Person {
private:
    IDArray taughtSubjects;

public:
    Teacher(const std::string& n, int i);

    void addSubject(int subjectId);
    const IDArray& getTaughtSubjects() const { return taughtSubjects; }

    void display() const override;
    std::string getType() const override { return "Teacher"; }
};

