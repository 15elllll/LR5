#pragma once
#include <string>

class Subject {
private:
    int id;
    std::string name;
    int teacherId;

public:
    Subject();
    Subject(int i, const std::string& n, int tId = -1);

    int getId() const { return id; }
    std::string getName() const { return name; }
    int getTeacherId() const { return teacherId; }
    void setTeacherId(int tId) { teacherId = tId; }
};

