#pragma once
#include <string>

class Assignment {
private:
    int id;
    std::string title;
    int subjectId;
    std::string type;
    int maxStudents;

public:
    Assignment();
    Assignment(int i, const std::string& t, int sId, const std::string& tp = "lab", int maxStud = 0);

    int getId() const { return id; }
    std::string getTitle() const { return title; }
    int getSubjectId() const { return subjectId; }
    std::string getType() const { return type; }
    int getMaxStudents() const { return maxStudents; }
    bool isReport() const { return type == "report"; }
};

