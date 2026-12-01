//преподаватель
#include "Teacher.h"
#include <iostream>

Teacher::Teacher(const std::string& n, int i) : Person(n, i) {}

void Teacher::addSubject(int subjectId) {
    taughtSubjects.add(subjectId);
}

void Teacher::display() const {
    std::cout << "Преподаватель: " << name << " (ID: " << id << ")" << std::endl;
}

