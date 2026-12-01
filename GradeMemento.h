#pragma once

class GradeMemento {
private:
    struct GradeRecord {
        int studentId;
        int assignmentId;
        int grade;
        bool approved;

        GradeRecord() : studentId(-1), assignmentId(-1), grade(-1), approved(false) {}
    };

    GradeRecord* records;
    int count;
    int capacity;

    void resize();

public:
    GradeMemento();
    ~GradeMemento();

    void addGrade(int studentId, int assignmentId, int grade);
    void approveSubmission(int studentId, int assignmentId);
    void rejectSubmission(int studentId, int assignmentId);
    int getGrade(int studentId, int assignmentId) const;
    bool isApproved(int studentId, int assignmentId) const;
};

