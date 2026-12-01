//хранилище оцено
#include "GradeMemento.h"

GradeMemento::GradeMemento() : records(nullptr), count(0), capacity(0) {}

GradeMemento::~GradeMemento() {
    delete[] records;
}

void GradeMemento::resize() {
    int newCapacity = (capacity == 0) ? 4 : capacity * 2;
    GradeRecord* newRecords = new GradeRecord[newCapacity];

    for (int i = 0; i < count; ++i) {
        newRecords[i] = records[i];
    }

    delete[] records;
    records = newRecords;
    capacity = newCapacity;
}

void GradeMemento::addGrade(int studentId, int assignmentId, int grade) {
    for (int i = 0; i < count; ++i) {
        if (records[i].studentId == studentId && records[i].assignmentId == assignmentId) {
            records[i].grade = grade;
            records[i].approved = true;
            return;
        }
    }
    if (count >= capacity) {
        resize();
    }

    records[count].studentId = studentId;
    records[count].assignmentId = assignmentId;
    records[count].grade = grade;
    records[count].approved = true;
    count++;
}

void GradeMemento::approveSubmission(int studentId, int assignmentId) {
    for (int i = 0; i < count; ++i) {
        if (records[i].studentId == studentId && records[i].assignmentId == assignmentId) {
            records[i].approved = true;
            return;
        }
    }

    if (count >= capacity) {
        resize();
    }

    records[count].studentId = studentId;
    records[count].assignmentId = assignmentId;
    records[count].grade = -1;
    records[count].approved = true;
    count++;
}

void GradeMemento::rejectSubmission(int studentId, int assignmentId) {
    for (int i = 0; i < count; ++i) {
        if (records[i].studentId == studentId && records[i].assignmentId == assignmentId) {
            records[i].approved = false;
            records[i].grade = -1;
            return;
        }
    }
}

int GradeMemento::getGrade(int studentId, int assignmentId) const {
    for (int i = 0; i < count; ++i) {
        if (records[i].studentId == studentId && records[i].assignmentId == assignmentId) {
            return records[i].grade;
        }
    }
    return -1;
}

bool GradeMemento::isApproved(int studentId, int assignmentId) const {
    for (int i = 0; i < count; ++i) {
        if (records[i].studentId == studentId && records[i].assignmentId == assignmentId) {
            return records[i].approved;
        }
    }
    return false;
}

