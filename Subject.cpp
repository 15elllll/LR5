//учебный предмет
#include "Subject.h"

Subject::Subject() : id(-1), name(""), teacherId(-1) {}

Subject::Subject(int i, const std::string& n, int tId) 
    : id(i), name(n), teacherId(tId) {}

