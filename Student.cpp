//студент
#include "Student.h"
#include <iostream>

Student::Student(const std::string& n, int i) : Person(n, i) {}

void Student::enrollSubject(int subjectId) {
    enrolledSubjects.add(subjectId);
}

void Student::submitAssignment(int assignmentId) {
    submittedAssignments.add(assignmentId);
}

void Student::enrollInReport(int assignmentId) {
    if (!enrolledReports.contains(assignmentId)) {
        enrolledReports.add(assignmentId);
    }
}

void Student::dropReport(int assignmentId) {
    enrolledReports.remove(assignmentId);
}

bool Student::hasSubmitted(int assignmentId) const {
    return submittedAssignments.contains(assignmentId);
}

bool Student::isEnrolledInReport(int assignmentId) const {
    return enrolledReports.contains(assignmentId);
}

void Student::display() const {
    std::cout << "Студент: " << name << " (ID: " << id << ")" << std::endl;
}

