#include "UniversitySystem.h"
#include <iostream>
#include <fstream>

using namespace std;

UniversitySystem::UniversitySystem()
    : people(nullptr), peopleCount(0), peopleCapacity(0),
      subjects(nullptr), subjectsCount(0), subjectsCapacity(0),
      assignments(nullptr), assignmentsCount(0), assignmentsCapacity(0),
      nextPersonId(1), nextSubjectId(1), nextAssignmentId(1) {}

UniversitySystem::~UniversitySystem() {
    for (int i = 0; i < peopleCount; ++i) {
        delete people[i];
    }
    delete[] people;
    delete[] subjects;
    delete[] assignments;
}

void UniversitySystem::resizePeopleArray() {
    int newCapacity = (peopleCapacity == 0) ? 4 : peopleCapacity * 2;
    Person** newArray = new Person*[newCapacity];
    for (int i = 0; i < peopleCount; ++i) newArray[i] = people[i];
    delete[] people;
    people = newArray;
    peopleCapacity = newCapacity;
}

void UniversitySystem::resizeSubjectsArray() {
    int newCapacity = (subjectsCapacity == 0) ? 4 : subjectsCapacity * 2;
    Subject* newArray = new Subject[newCapacity];
    for (int i = 0; i < subjectsCount; ++i) newArray[i] = subjects[i];
    delete[] subjects;
    subjects = newArray;
    subjectsCapacity = newCapacity;
}

void UniversitySystem::resizeAssignmentsArray() {
    int newCapacity = (assignmentsCapacity == 0) ? 4 : assignmentsCapacity * 2;
    Assignment* newArray = new Assignment[newCapacity];
    for (int i = 0; i < assignmentsCount; ++i) newArray[i] = assignments[i];
    delete[] assignments;
    assignments = newArray;
    assignmentsCapacity = newCapacity;
}

void UniversitySystem::addPerson(Person* person) {
    if (peopleCount >= peopleCapacity) resizePeopleArray();
    people[peopleCount++] = person;
    if (person->getId() >= nextPersonId) nextPersonId = person->getId() + 1;
}

void UniversitySystem::addSubject(const Subject& subject) {
    if (subjectsCount >= subjectsCapacity) resizeSubjectsArray();
    subjects[subjectsCount++] = subject;
    if (subject.getId() >= nextSubjectId) nextSubjectId = subject.getId() + 1;
}

void UniversitySystem::addAssignment(const Assignment& assignment) {
    if (assignmentsCount >= assignmentsCapacity) resizeAssignmentsArray();
    assignments[assignmentsCount++] = assignment;
    if (assignment.getId() >= nextAssignmentId) nextAssignmentId = assignment.getId() + 1;
}

Student* UniversitySystem::findStudent(int studentId) {
    for (int i = 0; i < peopleCount; ++i) {
        Student* student = dynamic_cast<Student*>(people[i]);
        if (student && student->getId() == studentId) return student;
    }
    return nullptr;
}

const Student* UniversitySystem::findStudent(int studentId) const {
    for (int i = 0; i < peopleCount; ++i) {
        const Student* student = dynamic_cast<const Student*>(people[i]);
        if (student && student->getId() == studentId) return student;
    }
    return nullptr;
}

Teacher* UniversitySystem::findTeacher(int teacherId) {
    for (int i = 0; i < peopleCount; ++i) {
        Teacher* teacher = dynamic_cast<Teacher*>(people[i]);
        if (teacher && teacher->getId() == teacherId) return teacher;
    }
    return nullptr;
}

const Teacher* UniversitySystem::findTeacher(int teacherId) const {
    for (int i = 0; i < peopleCount; ++i) {
        const Teacher* teacher = dynamic_cast<const Teacher*>(people[i]);
        if (teacher && teacher->getId() == teacherId) return teacher;
    }
    return nullptr;
}

Subject* UniversitySystem::findSubject(int subjectId) {
    for (int i = 0; i < subjectsCount; ++i) {
        if (subjects[i].getId() == subjectId) return &subjects[i];
    }
    return nullptr;
}

const Subject* UniversitySystem::findSubject(int subjectId) const {
    for (int i = 0; i < subjectsCount; ++i) {
        if (subjects[i].getId() == subjectId) return &subjects[i];
    }
    return nullptr;
}

Assignment* UniversitySystem::findAssignment(int assignmentId) {
    for (int i = 0; i < assignmentsCount; ++i) {
        if (assignments[i].getId() == assignmentId) return &assignments[i];
    }
    return nullptr;
}

const Assignment* UniversitySystem::findAssignment(int assignmentId) const {
    for (int i = 0; i < assignmentsCount; ++i) {
        if (assignments[i].getId() == assignmentId) return &assignments[i];
    }
    return nullptr;
}

void UniversitySystem::getTeacherSubjects(int teacherId, Subject*& result, int& resultCount) const {
    resultCount = 0;
    result = nullptr;
    for (int i = 0; i < subjectsCount; ++i) {
        if (subjects[i].getTeacherId() == teacherId) resultCount++;
    }
    if (resultCount > 0) {
        result = new Subject[resultCount];
        int index = 0;
        for (int i = 0; i < subjectsCount; ++i) {
            if (subjects[i].getTeacherId() == teacherId) result[index++] = subjects[i];
        }
    }
}

void UniversitySystem::getSubjectAssignments(int subjectId, Assignment*& result, int& resultCount) const {
    resultCount = 0;
    result = nullptr;
    for (int i = 0; i < assignmentsCount; ++i) {
        if (assignments[i].getSubjectId() == subjectId) resultCount++;
    }
    if (resultCount > 0) {
        result = new Assignment[resultCount];
        int index = 0;
        for (int i = 0; i < assignmentsCount; ++i) {
            if (assignments[i].getSubjectId() == subjectId) result[index++] = assignments[i];
        }
    }
}

bool UniversitySystem::teacherCreateAssignment(int teacherId, const Assignment& assignment) {
    Subject* subject = findSubject(assignment.getSubjectId());
    if (subject && subject->getTeacherId() == teacherId) {
        addAssignment(assignment);
        return true;
    }
    return false;
}

bool UniversitySystem::teacherEnrollStudent(int teacherId, int studentId, int subjectId) {
    Subject* subject = findSubject(subjectId);
    Student* student = findStudent(studentId);
    if (subject && student && subject->getTeacherId() == teacherId) {
        student->enrollSubject(subjectId);
        return true;
    }
    return false;
}

void UniversitySystem::assignTeacherToSubject(int teacherId, int subjectId) {
    Teacher* teacher = findTeacher(teacherId);
    Subject* subject = findSubject(subjectId);
    if (teacher && subject) {
        teacher->addSubject(subjectId);
        subject->setTeacherId(teacherId);
        cout << "Преподаватель " << teacher->getName() << " привязан к предмету " << subject->getName() << endl;
    } else {
        cout << "Ошибка: Преподаватель или предмет не найден!" << endl;
    }
}

void UniversitySystem::studentSubmitAssignment(int studentId, int assignmentId) {
    Student* student = findStudent(studentId);
    Assignment* assignment = findAssignment(assignmentId);

    if (!student) {
        cout << "Ошибка: Студент не найден!" << endl;
        return;
    }
    if (!assignment) {
        cout << "Ошибка: Задание не найдено!" << endl;
        return;
    }
    if (!student->getEnrolledSubjects().contains(assignment->getSubjectId())) {
        cout << "Ошибка: Вы не записаны на предмет этого задания!" << endl;
        cout << "Сначала запишитесь на предмет через преподавателя." << endl;
        return;
    }

    student->submitAssignment(assignmentId);
    cout << "Задание сдано успешно!" << endl;
}

void UniversitySystem::enrollStudentInReport(int studentId, int assignmentId) {
    Student* student = findStudent(studentId);
    Assignment* assignment = findAssignment(assignmentId);

    if (student && assignment && assignment->isReport()) {
        int enrolledCount = countStudentsEnrolledInReport(assignmentId);
        if (assignment->getMaxStudents() > 0 && enrolledCount >= assignment->getMaxStudents()) {
            cout << "Ошибка: Достигнут лимит записей на этот доклад!" << endl;
            return;
        }
        student->enrollInReport(assignmentId);
        cout << "Студент записан на доклад успешно!" << endl;
    } else {
        cout << "Ошибка: Студент, задание не найдено или задание не является докладом!" << endl;
    }
}

void UniversitySystem::studentDropReport(int studentId, int assignmentId) {
    Student* student = findStudent(studentId);
    if (student) {
        student->dropReport(assignmentId);
        cout << "Запись на доклад отменена!" << endl;
    } else {
        cout << "Ошибка: Студент не найден!" << endl;
    }
}

int UniversitySystem::countStudentsEnrolledInReport(int assignmentId) const {
    int count = 0;
    for (int i = 0; i < peopleCount; ++i) {
        const Student* student = dynamic_cast<const Student*>(people[i]);
        if (student && student->isEnrolledInReport(assignmentId)) count++;
    }
    return count;
}

bool UniversitySystem::hasStudentSubmittedAssignment(int studentId, int assignmentId) const {
    const Student* student = findStudent(studentId);
    return student && student->hasSubmitted(assignmentId);
}

void UniversitySystem::teacherApproveAssignment(int teacherId, int studentId, int assignmentId, int grade) {
    if (grade != -1) {
        gradeBook.addGrade(studentId, assignmentId, grade);
        cout << "Задание подтверждено с оценкой " << grade << "!" << endl;
    } else {
        gradeBook.approveSubmission(studentId, assignmentId);
        cout << "Задание подтверждено без оценки!" << endl;
    }
}

void UniversitySystem::teacherRejectAssignment(int teacherId, int studentId, int assignmentId) {
    gradeBook.rejectSubmission(studentId, assignmentId);
    cout << "Задание отклонено!" << endl;
}

void UniversitySystem::displayStudentSubmissionsForTeacher(int teacherId, int studentId) const {
    const Student* student = findStudent(studentId);
    const Teacher* teacher = findTeacher(teacherId);

    if (!student || !teacher) {
        cout << "Ошибка: Студент или преподаватель не найден!" << endl;
        return;
    }

    cout << "\nСданные задания студента " << student->getName() << endl;
    bool hasSubmittedForTeacher = false;
    const IDArray& submitted = student->getSubmittedAssignments();

    if (submitted.getCount() == 0) {
        cout << "Студент еще не сдал ни одного задания" << endl;
        return;
    }

    for (int i = 0; i < submitted.getCount(); ++i) {
        int assignmentId = submitted.get(i);
        const Assignment* assignment = findAssignment(assignmentId);

        if (assignment) {
            const Subject* subject = findSubject(assignment->getSubjectId());
            if (subject && subject->getTeacherId() == teacherId) {
                hasSubmittedForTeacher = true;
                cout << "ID задания: " << assignment->getId()
                     << " | Задание: " << assignment->getTitle()
                     << " | Предмет: " << subject->getName()
                     << " | Статус: " << (gradeBook.isApproved(studentId, assignmentId) ? "Подтверждено" : "Ожидает проверки")
                     << " | Оценка: " << (gradeBook.getGrade(studentId, assignmentId) != -1 ? to_string(gradeBook.getGrade(studentId, assignmentId)) : "Нет")
                     << endl;
            }
        }
    }

    if (!hasSubmittedForTeacher) {
        cout << "Студент не сдал ни одного задания по вашим предметам" << endl;
    }
}

void UniversitySystem::displayAllPeople() const {
    cout << "\nВсе пользователи" << endl;
    if (peopleCount == 0) {
        cout << "Нет пользователей в системе" << endl;
    } else {
        for (int i = 0; i < peopleCount; ++i) people[i]->display();
    }
}

void UniversitySystem::displayAllSubjects() const {
    cout << "\nВсе предметы" << endl;
    if (subjectsCount == 0) {
        cout << "Нет предметов в системе" << endl;
    } else {
        for (int i = 0; i < subjectsCount; ++i) {
            const Teacher* teacher = findTeacher(subjects[i].getTeacherId());
            cout << "Предмет: " << subjects[i].getName() << " (ID: " << subjects[i].getId()
                 << "), Преподаватель: " << (teacher ? teacher->getName() : "Не назначен") << endl;
        }
    }
}

void UniversitySystem::displayAllAssignments() const {
    cout << "\nВсе задания" << endl;
    if (assignmentsCount == 0) {
        cout << "Нет заданий в системе" << endl;
    } else {
        for (int i = 0; i < assignmentsCount; ++i) {
            const Subject* subject = findSubject(assignments[i].getSubjectId());
            cout << "Задание: " << assignments[i].getTitle() << " (ID: " << assignments[i].getId()
                 << ", Предмет: " << (subject ? subject->getName() : "Неизвестно")
                 << ", Тип: " << assignments[i].getType();
            if (assignments[i].isReport()) {
                cout << ", Макс. студентов: " << assignments[i].getMaxStudents()
                     << ", Записано: " << countStudentsEnrolledInReport(assignments[i].getId());
            }
            cout << ")" << endl;
        }
    }
}

void UniversitySystem::displayStudentSubmissions(int studentId) const {
    const Student* student = findStudent(studentId);
    if (student) {
        cout << "\nСданные задания студента " << student->getName() << endl;
        const IDArray& submitted = student->getSubmittedAssignments();
        if (submitted.getCount() == 0) {
            cout << "Нет сданных заданий" << endl;
        } else {
            for (int i = 0; i < submitted.getCount(); ++i) {
                int assignmentId = submitted.get(i);
                const Assignment* assignment = findAssignment(assignmentId);
                if (assignment) {
                    cout << "Задание: " << assignment->getTitle()
                         << " | Подтверждено: " << (gradeBook.isApproved(studentId, assignmentId) ? "Да" : "Нет")
                         << " | Оценка: " << (gradeBook.getGrade(studentId, assignmentId) != -1 ? to_string(gradeBook.getGrade(studentId, assignmentId)) : "Нет") << endl;
                }
            }
        }

        const IDArray& reports = student->getEnrolledReports();
        if (reports.getCount() > 0) {
            cout << "\nДоклады, на которые записан студент:" << endl;
            for (int i = 0; i < reports.getCount(); ++i) {
                int assignmentId = reports.get(i);
                const Assignment* assignment = findAssignment(assignmentId);
                if (assignment) cout << "Доклад: " << assignment->getTitle() << endl;
            }
        }
    } else {
        cout << "Студент не найден!" << endl;
    }
}

void UniversitySystem::displayTeacherSubjects(int teacherId) const {
    const Teacher* teacher = findTeacher(teacherId);
    if (teacher) {
        cout << "\nПредметы преподавателя " << teacher->getName() << endl;
        Subject* mySubjects;
        int subjectCount;
        getTeacherSubjects(teacherId, mySubjects, subjectCount);

        if (subjectCount == 0) {
            cout << "Нет назначенных предметов" << endl;
        } else {
            for (int i = 0; i < subjectCount; ++i) {
                cout << "Предмет: " << mySubjects[i].getName() << " (ID: " << mySubjects[i].getId() << ")" << endl;
            }
            delete[] mySubjects;
        }
    } else {
        cout << "Преподаватель не найден!" << endl;
    }
}

void UniversitySystem::displayTeacherAssignments(int teacherId) const {
    const Teacher* teacher = findTeacher(teacherId);
    if (teacher) {
        cout << "\nЗадания преподавателя " << teacher->getName() << endl;
        Subject* mySubjects;
        int subjectCount;
        getTeacherSubjects(teacherId, mySubjects, subjectCount);

        if (subjectCount == 0) {
            cout << "Нет назначенных предметов" << endl;
        } else {
            for (int i = 0; i < subjectCount; ++i) {
                Assignment* subjectAssignments;
                int assignmentCount;
                getSubjectAssignments(mySubjects[i].getId(), subjectAssignments, assignmentCount);

                cout << "Предмет: " << mySubjects[i].getName() << " (ID: " << mySubjects[i].getId() << ")" << endl;
                if (assignmentCount == 0) {
                    cout << "  Нет заданий" << endl;
                } else {
                    for (int j = 0; j < assignmentCount; ++j) {
                        cout << "  - " << subjectAssignments[j].getTitle() << " (ID: " << subjectAssignments[j].getId()
                             << ", Тип: " << subjectAssignments[j].getType() << ")" << endl;
                    }
                    delete[] subjectAssignments;
                }
            }
            delete[] mySubjects;
        }
    } else {
        cout << "Преподаватель не найден!" << endl;
    }
}

void UniversitySystem::displayStudentsForTeacherSubject(int teacherId, int subjectId) const {
    const Subject* subject = findSubject(subjectId);
    if (!subject || subject->getTeacherId() != teacherId) {
        cout << "Ошибка: Предмет не найден или не принадлежит преподавателю!" << endl;
        return;
    }

    cout << "\nСтуденты, зарегистрированные на предмете " << subject->getName() << endl;
    bool found = false;
    for (int i = 0; i < peopleCount; ++i) {
        const Student* student = dynamic_cast<const Student*>(people[i]);
        if (student && student->getEnrolledSubjects().contains(subjectId)) {
            cout << "Студент: " << student->getName() << " (ID: " << student->getId() << ")" << endl;
            found = true;
        }
    }
    if (!found) cout << "На предмете нет студентов" << endl;
}

void UniversitySystem::displaySubmittedAssignmentsForTeacher(int teacherId) const {
    const Teacher* teacher = findTeacher(teacherId);
    if (!teacher) {
        cout << "Преподаватель не найден!" << endl;
        return;
    }

    cout << "\nСданные задания для " << teacher->getName() << endl;
    bool foundAny = false;

    Subject* mySubjects;
    int subjectCount;
    getTeacherSubjects(teacherId, mySubjects, subjectCount);

    if (subjectCount == 0) {
        cout << "Нет назначенных предметов" << endl;
        return;
    }

    for (int s = 0; s < subjectCount; ++s) {
        bool foundForSubject = false;
        cout << "\nПредмет: " << mySubjects[s].getName() << " (ID: " << mySubjects[s].getId() << ")" << endl;

        for (int i = 0; i < peopleCount; ++i) {
            const Student* student = dynamic_cast<const Student*>(people[i]);
            if (student && student->getEnrolledSubjects().contains(mySubjects[s].getId())) {
                const IDArray& submitted = student->getSubmittedAssignments();

                for (int j = 0; j < submitted.getCount(); ++j) {
                    int assignmentId = submitted.get(j);
                    const Assignment* assignment = findAssignment(assignmentId);

                    if (assignment && assignment->getSubjectId() == mySubjects[s].getId()) {
                        foundForSubject = true;
                        foundAny = true;

                        cout << "  Студент: " << student->getName() << " (ID: " << student->getId() << ")" << endl;
                        cout << "    Задание: " << assignment->getTitle() << " (ID: " << assignment->getId() << ")" << endl;
                        cout << "    Статус: " << (gradeBook.isApproved(student->getId(), assignmentId) ? "Подтверждено" : "Ожидает проверки") << endl;
                        if (gradeBook.isApproved(student->getId(), assignmentId)) {
                            int grade = gradeBook.getGrade(student->getId(), assignmentId);
                            if (grade != -1) cout << "    Оценка: " << grade << endl;
                        }
                        cout << endl;
                    }
                }
            }
        }
        if (!foundForSubject) cout << "  Нет сданных заданий по этому предмету" << endl;
    }

    delete[] mySubjects;
    if (!foundAny) cout << "Нет сданных заданий для проверки" << endl;
}

void UniversitySystem::exportSubjectResultsToFile(int subjectId, const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: Не удалось открыть файл для записи!" << endl;
        return;
    }

    const Subject* subject = findSubject(subjectId);
    if (!subject) {
        cout << "Ошибка: Предмет не найден!" << endl;
        file.close();
        return;
    }

    file << "Отчет по предмету:" << endl;
    file << "Предмет: " << subject->getName() << " (ID: " << subject->getId() << ")" << endl;

    const Teacher* teacher = findTeacher(subject->getTeacherId());
    file << "Преподаватель: " << (teacher ? teacher->getName() : "Не назначен") << endl;
    file << "Студенты и оценки:" << endl;

    for (int i = 0; i < peopleCount; ++i) {
        const Student* student = dynamic_cast<const Student*>(people[i]);
        if (student && student->getEnrolledSubjects().contains(subjectId)) {
            file << endl << "Студент: " << student->getName() << " (ID: " << student->getId() << ")" << endl;
            file << "Оценки: ";

            bool hasGrades = false;
            double sum = 0;
            int gradeCount = 0;

            for (int j = 0; j < assignmentsCount; ++j) {
                if (assignments[j].getSubjectId() == subjectId) {
                    int grade = gradeBook.getGrade(student->getId(), assignments[j].getId());
                    if (grade != -1) {
                        file << assignments[j].getTitle() << ": " << grade << "  ";
                        sum += grade;
                        gradeCount++;
                        hasGrades = true;
                    }
                }
            }

            if (!hasGrades) {
                file << "Нет оценок";
            } else {
                file << endl << "Средний балл: " << (sum / gradeCount);
            }
            file << endl;
        }
    }

    file.close();
    cout << "Отчет по предмету успешно сохранен в файл: " << filename << endl;
}

void UniversitySystem::addStudentFromInput() {
    string name;
    cout << "Введите имя студента: ";
    cin.ignore();
    getline(cin, name);
    addPerson(new Student(name, nextPersonId++));
    cout << "Студент добавлен успешно!" << endl;
}

void UniversitySystem::addTeacherFromInput() {
    string name;
    cout << "Введите имя преподавателя: ";
    cin.ignore();
    getline(cin, name);
    addPerson(new Teacher(name, nextPersonId++));
    cout << "Преподаватель добавлен успешно!" << endl;
}

void UniversitySystem::addSubjectFromInput() {
    string name;
    cout << "Введите название предмета: ";
    cin.ignore();
    getline(cin, name);
    addSubject(Subject(nextSubjectId++, name));
    cout << "Предмет добавлен успешно!" << endl;
}

void UniversitySystem::teacherAddAssignmentFromInput(int teacherId) {
    string title, type;
    int subjectId, maxStudents = 0;

    cout << "Введите название задания: ";
    cin.ignore();
    getline(cin, title);

    cout << "Введите тип задания (lab/report): ";
    cin >> type;

    Subject* mySubjects;
    int subjectCount;
    getTeacherSubjects(teacherId, mySubjects, subjectCount);

    if (subjectCount == 0) {
        cout << "У вас нет назначенных предметов!" << endl;
        return;
    }

    cout << "Ваши предметы:" << endl;
    for (int i = 0; i < subjectCount; ++i) {
        cout << "ID: " << mySubjects[i].getId() << " - " << mySubjects[i].getName() << endl;
    }

    cout << "Введите ID предмета: ";
    cin >> subjectId;

    bool validSubject = false;
    for (int i = 0; i < subjectCount; ++i) {
        if (mySubjects[i].getId() == subjectId) {
            validSubject = true;
            break;
        }
    }
    delete[] mySubjects;

    if (!validSubject) {
        cout << "Ошибка: Это не ваш предмет!" << endl;
        return;
    }

    if (type == "report") {
        cout << "Введите максимальное количество студентов для доклада: ";
        cin >> maxStudents;
    }

    Assignment newAssignment(nextAssignmentId++, title, subjectId, type, maxStudents);
    if (teacherCreateAssignment(teacherId, newAssignment)) {
        cout << "Задание добавлено успешно!" << endl;
    } else {
        cout << "Ошибка: Не удалось добавить задание!" << endl;
    }
}

void UniversitySystem::teacherEnrollStudentFromInput(int teacherId) {
    int studentId, subjectId;

    Subject* mySubjects;
    int subjectCount;
    getTeacherSubjects(teacherId, mySubjects, subjectCount);

    if (subjectCount == 0) {
        cout << "У вас нет назначенных предметов!" << endl;
        return;
    }

    cout << "Ваши предметы:" << endl;
    for (int i = 0; i < subjectCount; ++i) {
        cout << "ID: " << mySubjects[i].getId() << " - " << mySubjects[i].getName() << endl;
    }

    cout << "Введите ID предмета: ";
    cin >> subjectId;

    bool validSubject = false;
    for (int i = 0; i < subjectCount; ++i) {
        if (mySubjects[i].getId() == subjectId) {
            validSubject = true;
            break;
        }
    }
    delete[] mySubjects;

    if (!validSubject) {
        cout << "Ошибка: Это не ваш предмет!" << endl;
        return;
    }

    cout << "Введите ID студента: ";
    cin >> studentId;

    if (!findStudent(studentId)) {
        cout << "Ошибка: Студент с ID " << studentId << " не найден!" << endl;
        return;
    }

    if (teacherEnrollStudent(teacherId, studentId, subjectId)) {
        cout << "Студент успешно записан на предмет!" << endl;
    } else {
        cout << "Ошибка: Не удалось записать студента на предмет!" << endl;
    }
}

bool UniversitySystem::checkAndCreateIfNotExists(int& id, const string& type) {
    bool exists = false;
    if (type == "student") exists = (findStudent(id) != nullptr);
    else if (type == "teacher") exists = (findTeacher(id) != nullptr);
    else if (type == "subject") exists = (findSubject(id) != nullptr);
    else if (type == "assignment") exists = (findAssignment(id) != nullptr);

    if (!exists) {
        cout << "Ошибка: ID " << id << " не найден!" << endl;
        return false;
    }
    return true;
}
