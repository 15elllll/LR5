//задание
#include "Assignment.h"

Assignment::Assignment() : id(-1), title(""), subjectId(-1), type(""), maxStudents(0) {}

Assignment::Assignment(int i, const std::string& t, int sId, const std::string& tp, int maxStud)
    : id(i), title(t), subjectId(sId), type(tp), maxStudents(maxStud) {}

