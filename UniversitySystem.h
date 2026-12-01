#pragma once
#include <string>
#include "Person.h"
#include "Student.h"
#include "Teacher.h"
#include "Subject.h"
#include "Assignment.h"
#include "GradeMemento.h"

class UniversitySystem {
private:
    Person** people;
    int peopleCount;
    int peopleCapacity;

    Subject* subjects;
    int subjectsCount;
    int subjectsCapacity;

    Assignment* assignments;
    int assignmentsCount;
    int assignmentsCapacity;

    GradeMemento gradeBook;

    int nextPersonId;
    int nextSubjectId;
    int nextAssignmentId;

    void resizePeopleArray();
    void resizeSubjectsArray();
    void resizeAssignmentsArray();

public:
    UniversitySystem();
    ~UniversitySystem();

    void addPerson(Person* person);
    void addSubject(const Subject& subject);
    void addAssignment(const Assignment& assignment);

    Student* findStudent(int studentId);
    const Student* findStudent(int studentId) const;
    Teacher* findTeacher(int teacherId);
    const Teacher* findTeacher(int teacherId) const;
    Subject* findSubject(int subjectId);
    const Subject* findSubject(int subjectId) const;
    Assignment* findAssignment(int assignmentId);
    const Assignment* findAssignment(int assignmentId) const;

    void getTeacherSubjects(int teacherId, Subject*& result, int& resultCount) const;
    void getSubjectAssignments(int subjectId, Assignment*& result, int& resultCount) const;

    bool teacherCreateAssignment(int teacherId, const Assignment& assignment);
    bool teacherEnrollStudent(int teacherId, int studentId, int subjectId);
    void assignTeacherToSubject(int teacherId, int subjectId);

    void studentSubmitAssignment(int studentId, int assignmentId);
    void enrollStudentInReport(int studentId, int assignmentId);
    void studentDropReport(int studentId, int assignmentId);
    int countStudentsEnrolledInReport(int assignmentId) const;
    bool hasStudentSubmittedAssignment(int studentId, int assignmentId) const;

    void teacherApproveAssignment(int teacherId, int studentId, int assignmentId, int grade = -1);
    void teacherRejectAssignment(int teacherId, int studentId, int assignmentId);

    void displayStudentSubmissionsForTeacher(int teacherId, int studentId) const;
    void displayAllPeople() const;
    void displayAllSubjects() const;
    void displayAllAssignments() const;
    void displayStudentSubmissions(int studentId) const;
    void displayTeacherSubjects(int teacherId) const;
    void displayTeacherAssignments(int teacherId) const;
    void displayStudentsForTeacherSubject(int teacherId, int subjectId) const;
    void displaySubmittedAssignmentsForTeacher(int teacherId) const;

    void exportSubjectResultsToFile(int subjectId, const std::string& filename) const;

    void addStudentFromInput();
    void addTeacherFromInput();
    void addSubjectFromInput();
    void teacherAddAssignmentFromInput(int teacherId);
    void teacherEnrollStudentFromInput(int teacherId);
    bool checkAndCreateIfNotExists(int& id, const std::string& type);
};

