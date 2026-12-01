#pragma once
#include "Person.h"
#include "IDArray.h"
#include <string>

class Student : public Person {
private:
    IDArray enrolledSubjects;
    IDArray submittedAssignments;
    IDArray enrolledReports;

public:
    Student(const std::string& n, int i);

    void enrollSubject(int subjectId);
    void submitAssignment(int assignmentId);
    void enrollInReport(int assignmentId);
    void dropReport(int assignmentId);

    bool hasSubmitted(int assignmentId) const;
    bool isEnrolledInReport(int assignmentId) const;

    const IDArray& getEnrolledSubjects() const { return enrolledSubjects; }
    const IDArray& getSubmittedAssignments() const { return submittedAssignments; }
    const IDArray& getEnrolledReports() const { return enrolledReports; }

    void display() const override;
    std::string getType() const override { return "Student"; }
};

