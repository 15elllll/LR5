#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Person {
protected:
    string name;
    int id;

public:
    Person(const string& n, int i) : name(n), id(i) {}
    virtual ~Person() = default;
    
    virtual void display() const = 0;
    virtual string getType() const = 0;
    
    string getName() const { return name; }
    int getId() const { return id; }
};

class IDArray {
private:
    int* data;
    int count;
    int capacity;

    void resize() {
        int newCapacity = (capacity == 0) ? 4 : capacity * 2;
        int* newData = new int[newCapacity];
        
        for (int i = 0; i < count; ++i) {
            newData[i] = data[i];
        }
        
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    IDArray() : data(nullptr), count(0), capacity(0) {}
    
    ~IDArray() {
        delete[] data;
    }
    
    void add(int id) {
        if (contains(id)) return;
        
        if (count >= capacity) {
            resize();
        }
        data[count++] = id;
    }
    
    void remove(int id) {
        for (int i = 0; i < count; ++i) {
            if (data[i] == id) {
                for (int j = i; j < count - 1; ++j) {
                    data[j] = data[j + 1];
                }
                count--;
                return;
            }
        }
    }
    
    bool contains(int id) const {
        for (int i = 0; i < count; ++i) {
            if (data[i] == id) {
                return true;
            }
        }
        return false;
    }
    
    int getCount() const { return count; }
    int get(int index) const { return data[index]; }
    
    const int* getAll() const { return data; }
};

class Subject {
private:
    int id;
    string name;
    int teacherId;

public:
    Subject() : id(-1), name(""), teacherId(-1) {}
    Subject(int i, const string& n, int tId = -1) : id(i), name(n), teacherId(tId) {}
    int getId() const { return id; }
    string getName() const { return name; }
    int getTeacherId() const { return teacherId; }
    void setTeacherId(int tId) { teacherId = tId; }
};

class Assignment {
private:
    int id;
    string title;
    int subjectId;
    string type;
    int maxStudents;

public:
    Assignment() : id(-1), title(""), subjectId(-1), type(""), maxStudents(0) {}
    Assignment(int i, const string& t, int sId, const string& tp = "lab", int maxStud = 0) 
        : id(i), title(t), subjectId(sId), type(tp), maxStudents(maxStud) {}
    int getId() const { return id; }
    string getTitle() const { return title; }
    int getSubjectId() const { return subjectId; }
    string getType() const { return type; }
    int getMaxStudents() const { return maxStudents; }
    bool isReport() const { return type == "report"; }
};

class Student : public Person {
private:
    IDArray enrolledSubjects;//на какие записан
    IDArray submittedAssignments;//сдано что
    IDArray enrolledReports;//запись на доклады

public:
    Student(const string& n, int i) : Person(n, i) {}
    
    void enrollSubject(int subjectId) {//запись
        enrolledSubjects.add(subjectId);
    }
    
    void submitAssignment(int assignmentId) {//сдача
        submittedAssignments.add(assignmentId);
    }
    
    void enrollInReport(int assignmentId) {//запись на дрклад
        if (!enrolledReports.contains(assignmentId)) {
            enrolledReports.add(assignmentId);
        }
    }
    
    void dropReport(int assignmentId) {
        enrolledReports.remove(assignmentId);
    }
    
    bool hasSubmitted(int assignmentId) const {//сдал ли задание
        return submittedAssignments.contains(assignmentId);
    }
    
    bool isEnrolledInReport(int assignmentId) const {//записан ли на доклад
        return enrolledReports.contains(assignmentId);
    }
    
    const IDArray& getEnrolledSubjects() const { return enrolledSubjects; }
    const IDArray& getSubmittedAssignments() const { return submittedAssignments; }
    const IDArray& getEnrolledReports() const { return enrolledReports; }
    
    void display() const override {
        cout << "Студент: " << name << " (ID: " << id << ")" << endl;
    }
    
    string getType() const override { return "Student"; }
};

class Teacher : public Person {
private:
    IDArray taughtSubjects;//что преподает

public:
    Teacher(const string& n, int i) : Person(n, i) {}
    
    void addSubject(int subjectId) {
        taughtSubjects.add(subjectId);
    }
    
    const IDArray& getTaughtSubjects() const { return taughtSubjects; }
    
    void display() const override {
        cout << "Преподаватель: " << name << " (ID: " << id << ")" << endl;
    }
    
    string getType() const override { return "Teacher"; }
};

class GradeMemento {//хранитель
private:
    struct GradeRecord {
        int studentId;
        int assignmentId;
        int grade;
        bool approved;
        
        GradeRecord() : studentId(-1), assignmentId(-1), grade(-1), approved(false) {}
    };
    
    GradeRecord* records;//состояние оценок
    int count;
    int capacity;

    void resize() {
        int newCapacity = (capacity == 0) ? 4 : capacity * 2;
        GradeRecord* newRecords = new GradeRecord[newCapacity];
        
        for (int i = 0; i < count; ++i) {
            newRecords[i] = records[i];
        }
        
        delete[] records;
        records = newRecords;
        capacity = newCapacity;
    }

public:
    GradeMemento() : records(nullptr), count(0), capacity(0) {}
    
    ~GradeMemento() {
        delete[] records;
    }
    
    void addGrade(int studentId, int assignmentId, int grade) {//сохраняет состояние
		for (int i = 0; i < count; ++i) {//ищет сущ или создает новую
            if (records[i].studentId == studentId && records[i].assignmentId == assignmentId) {
                records[i].grade = grade;//обновляем состояние
                return;
            }
        }
        if (count >= capacity) {
            resize();
        }
        
        records[count].studentId = studentId;//новое состояние
        records[count].assignmentId = assignmentId;
        records[count].grade = grade;
        records[count].approved = true;
        count++;
    }
    
    void approveSubmission(int studentId, int assignmentId) {//подтв задания
        for (int i = 0; i < count; ++i) {
            if (records[i].studentId == studentId && records[i].assignmentId == assignmentId) {
                records[i].approved = true;
                return;
            }
        }
        
        if (count >= capacity) {//нет-создаем новую
            resize();
        }
        
        records[count].studentId = studentId;
        records[count].assignmentId = assignmentId;
        records[count].grade = -1;
        records[count].approved = true;
        count++;
    }
    
    void rejectSubmission(int studentId, int assignmentId) {//отклоннение
        for (int i = 0; i < count; ++i) {
            if (records[i].studentId == studentId && records[i].assignmentId == assignmentId) {
                records[i].approved = false;
                return;
            }
        }
    }
    
    int getGrade(int studentId, int assignmentId) const {//восстанавливает состояние
        for (int i = 0; i < count; ++i) {
            if (records[i].studentId == studentId && records[i].assignmentId == assignmentId) {
                return records[i].grade;//сохраненное
            }
        }
        return -1;
    }
    
    bool isApproved(int studentId, int assignmentId) const {
        for (int i = 0; i < count; ++i) {
            if (records[i].studentId == studentId && records[i].assignmentId == assignmentId) {
                return records[i].approved;
            }
        }
        return false;
    }
};

class UniversitySystem {//фасад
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
    
    GradeMemento gradeBook;//хранииель
    
    int nextPersonId;
    int nextSubjectId;
    int nextAssignmentId;

    void resizePeopleArray() {
        int newCapacity = (peopleCapacity == 0) ? 4 : peopleCapacity * 2;
        Person** newArray = new Person*[newCapacity];
        
        for (int i = 0; i < peopleCount; ++i) {
            newArray[i] = people[i];
        }
        
        delete[] people;
        people = newArray;
        peopleCapacity = newCapacity;
    }
    
    void resizeSubjectsArray() {
        int newCapacity = (subjectsCapacity == 0) ? 4 : subjectsCapacity * 2;
        Subject* newArray = new Subject[newCapacity];
        
        for (int i = 0; i < subjectsCount; ++i) {
            newArray[i] = subjects[i];
        }
        
        delete[] subjects;
        subjects = newArray;
        subjectsCapacity = newCapacity;
    }
    
    void resizeAssignmentsArray() {
        int newCapacity = (assignmentsCapacity == 0) ? 4 : assignmentsCapacity * 2;
        Assignment* newArray = new Assignment[newCapacity];
        
        for (int i = 0; i < assignmentsCount; ++i) {
            newArray[i] = assignments[i];
        }
        
        delete[] assignments;
        assignments = newArray;
        assignmentsCapacity = newCapacity;
    }

public:
    UniversitySystem() 
        : people(nullptr), peopleCount(0), peopleCapacity(0),
          subjects(nullptr), subjectsCount(0), subjectsCapacity(0),
          assignments(nullptr), assignmentsCount(0), assignmentsCapacity(0),
          nextPersonId(1), nextSubjectId(1), nextAssignmentId(1) {}
    
    ~UniversitySystem() {
        for (int i = 0; i < peopleCount; ++i) {
            delete people[i];
        }
        delete[] people;
        delete[] subjects;
        delete[] assignments;
    }
    
    void addPerson(Person* person) {
        if (peopleCount >= peopleCapacity) {
            resizePeopleArray();
        }
        people[peopleCount++] = person;
        
        if (person->getId() >= nextPersonId) {
            nextPersonId = person->getId() + 1;
        }
    }
    
    void addSubject(const Subject& subject) {
        if (subjectsCount >= subjectsCapacity) {
            resizeSubjectsArray();
        }
        subjects[subjectsCount++] = subject;
        
        if (subject.getId() >= nextSubjectId) {
            nextSubjectId = subject.getId() + 1;
        }
    }
    
    void addAssignment(const Assignment& assignment) {
        if (assignmentsCount >= assignmentsCapacity) {
            resizeAssignmentsArray();
        }
        assignments[assignmentsCount++] = assignment;
        
        if (assignment.getId() >= nextAssignmentId) {
            nextAssignmentId = assignment.getId() + 1;
        }
    }
    
    Student* findStudent(int studentId) {
        for (int i = 0; i < peopleCount; ++i) {
            Student* student = dynamic_cast<Student*>(people[i]);
            if (student && student->getId() == studentId) {
                return student;
            }
        }
        return nullptr;
    }
    
    const Student* findStudent(int studentId) const {
        for (int i = 0; i < peopleCount; ++i) {
            const Student* student = dynamic_cast<const Student*>(people[i]);
            if (student && student->getId() == studentId) {
                return student;
            }
        }
        return nullptr;
    }
    
    Teacher* findTeacher(int teacherId) {
        for (int i = 0; i < peopleCount; ++i) {
            Teacher* teacher = dynamic_cast<Teacher*>(people[i]);
            if (teacher && teacher->getId() == teacherId) {
                return teacher;
            }
        }
        return nullptr;
    }
    
    const Teacher* findTeacher(int teacherId) const {
        for (int i = 0; i < peopleCount; ++i) {
            const Teacher* teacher = dynamic_cast<const Teacher*>(people[i]);
            if (teacher && teacher->getId() == teacherId) {
                return teacher;
            }
        }
        return nullptr;
    }
    
    Subject* findSubject(int subjectId) {
        for (int i = 0; i < subjectsCount; ++i) {
            if (subjects[i].getId() == subjectId) {
                return &subjects[i];
            }
        }
        return nullptr;
    }
    
    const Subject* findSubject(int subjectId) const {
        for (int i = 0; i < subjectsCount; ++i) {
            if (subjects[i].getId() == subjectId) {
                return &subjects[i];
            }
        }
        return nullptr;
    }
    
    Assignment* findAssignment(int assignmentId) {
        for (int i = 0; i < assignmentsCount; ++i) {
            if (assignments[i].getId() == assignmentId) {
                return &assignments[i];
            }
        }
        return nullptr;
    }
    
    const Assignment* findAssignment(int assignmentId) const {
        for (int i = 0; i < assignmentsCount; ++i) {
            if (assignments[i].getId() == assignmentId) {
                return &assignments[i];
            }
        }
        return nullptr;
    }
    
    void getTeacherSubjects(int teacherId, Subject*& result, int& resultCount) const {//предметы преподавателя
        resultCount = 0;
        result = nullptr;
        
        for (int i = 0; i < subjectsCount; ++i) {
            if (subjects[i].getTeacherId() == teacherId) {
                resultCount++;
            }
        }
        
        if (resultCount > 0) {
            result = new Subject[resultCount];
            int index = 0;
            for (int i = 0; i < subjectsCount; ++i) {
                if (subjects[i].getTeacherId() == teacherId) {
                    result[index++] = subjects[i];
                }
            }
        }
    }
    
    void getSubjectAssignments(int subjectId, Assignment*& result, int& resultCount) const {//задания по предмету
        resultCount = 0;
        result = nullptr;
        
        for (int i = 0; i < assignmentsCount; ++i) {
            if (assignments[i].getSubjectId() == subjectId) {
                resultCount++;
            }
        }
        
        if (resultCount > 0) {
            result = new Assignment[resultCount];
            int index = 0;
            for (int i = 0; i < assignmentsCount; ++i) {
                if (assignments[i].getSubjectId() == subjectId) {
                    result[index++] = assignments[i];
                }
            }
        }
    }

    bool teacherCreateAssignment(int teacherId, const Assignment& assignment) {//преподаватель создает задание
        Subject* subject = findSubject(assignment.getSubjectId());
        if (subject && subject->getTeacherId() == teacherId) {
            addAssignment(assignment);
            return true;
        }
        return false;
    }
    
    bool teacherEnrollStudent(int teacherId, int studentId, int subjectId) {//регистрирует студента
        Subject* subject = findSubject(subjectId);
        Student* student = findStudent(studentId);
        
        if (subject && student && subject->getTeacherId() == teacherId) {
            student->enrollSubject(subjectId);
            return true;
        }
        return false;
    }
    
    void assignTeacherToSubject(int teacherId, int subjectId) {//привязка преподавателя
        Teacher* teacher = findTeacher(teacherId);
        Subject* subject = findSubject(subjectId);
        
        if (teacher && subject) {
            teacher->addSubject(subjectId);//добавление предмета преподавателю
            subject->setTeacherId(teacherId);//установка преподавателя предмету
            cout << "Преподаватель " << teacher->getName() << " привязан к предмету " << subject->getName() << endl;
        } else {
            cout << "Ошибка: Преподаватель или предмет не найден!" << endl;
        }
    }
    
    
    void studentSubmitAssignment(int studentId, int assignmentId) {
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
    
    void enrollStudentInReport(int studentId, int assignmentId) {//доклад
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
    
    void studentDropReport(int studentId, int assignmentId) {
        Student* student = findStudent(studentId);
        if (student) {
            student->dropReport(assignmentId);
            cout << "Запись на доклад отменена!" << endl;
        } else {
            cout << "Ошибка: Студент не найден!" << endl;
        }
    }
    
    int countStudentsEnrolledInReport(int assignmentId) const {//сколько на докладе
        int count = 0;
        for (int i = 0; i < peopleCount; ++i) {
            Student* student = dynamic_cast<Student*>(people[i]);
            if (student && student->isEnrolledInReport(assignmentId)) {
                count++;
            }
        }
        return count;
    }
    
    bool hasStudentSubmittedAssignment(int studentId, int assignmentId) const {//сдал ли задание
        const Student* student = findStudent(studentId);
        return student && student->hasSubmitted(assignmentId);
    }
    
    void teacherApproveAssignment(int teacherId, int studentId, int assignmentId, int grade = -1) {//подтверждение задания
        gradeBook.approveSubmission(studentId, assignmentId);//сохраняем состояние
        if (grade != -1) {
            gradeBook.addGrade(studentId, assignmentId, grade);//сохранение состояния
            cout << "Задание подтверждено с оценкой " << grade << "!" << endl;
        } else {
            cout << "Задание подтверждено без оценки!" << endl;
        }
    }
    
    void teacherRejectAssignment(int teacherId, int studentId, int assignmentId) {
        gradeBook.rejectSubmission(studentId, assignmentId);
        cout << "Задание отклонено!" << endl;
    }
    
    void displayStudentSubmissionsForTeacher(int teacherId, int studentId) const {//сданные задания студента у преподавателя
        const Student* student = findStudent(studentId);
        const Teacher* teacher = findTeacher(teacherId);
        
        if (!student || !teacher) {
            cout << "Ошибка: Студент или преподаватель не найден!" << endl;
            return;
        }
        
        cout << "\nСданные задания студента" << student->getName() << endl;
        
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
                if (subject && subject->getTeacherId() == teacherId) {//относится ли задание к предмету преподавталея
                    if (!hasSubmittedForTeacher) {
                        hasSubmittedForTeacher = true;
                    }
                    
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
    
    void displayAllPeople() const {
        cout << "\nВсе пользователи" << endl;
        if (peopleCount == 0) {
            cout << "Нет пользователей в системе" << endl;
        } else {
            for (int i = 0; i < peopleCount; ++i) {
                people[i]->display();
            }
        }
    }
    
    void displayAllSubjects() const {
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
    
    void displayAllAssignments() const {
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
    
    void displayStudentSubmissions(int studentId) const {
        const Student* student = findStudent(studentId);
        if (student) {
            cout << "\nСданные задания студента " << student->getName()<< endl;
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
                    if (assignment) {
                        cout << "Доклад: " << assignment->getTitle() << endl;
                    }
                }
            }
        } else {
            cout << "Студент не найден!" << endl;
        }
    }
    
    void displayTeacherSubjects(int teacherId) const {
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
    
    void displayTeacherAssignments(int teacherId) const {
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
    
    void displayStudentsForTeacherSubject(int teacherId, int subjectId) const {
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
        if (!found) {
            cout << "На предмете нет студентов" << endl;
        }
    }
    
    void displaySubmittedAssignmentsForTeacher(int teacherId) const {//сданные задания на предмете преподавателя
        const Teacher* teacher = findTeacher(teacherId);
        if (!teacher) {
            cout << "Преподаватель не найден!" << endl;
            return;
        }
        
        cout << "\nСданные задания для " << teacher->getName() << endl;
        bool foundAny = false;
        
        Subject* mySubjects;//все предметы преподавателя
        int subjectCount;
        getTeacherSubjects(teacherId, mySubjects, subjectCount);
        
        if (subjectCount == 0) {
            cout << "Нет назначенных предметов" << endl;
            return;
        }
        
        for (int s = 0; s < subjectCount; ++s) {
            bool foundForSubject = false;
            cout << "\nПредмет: " << mySubjects[s].getName() << " (ID: " << mySubjects[s].getId() << ")" << endl;
            
            for (int i = 0; i < peopleCount; ++i) {//кто записан
                const Student* student = dynamic_cast<const Student*>(people[i]);
                if (student && student->getEnrolledSubjects().contains(mySubjects[s].getId())) {
                    const IDArray& submitted = student->getSubmittedAssignments();
                    
                    for (int j = 0; j < submitted.getCount(); ++j) {//каждое сданное
                        int assignmentId = submitted.get(j);
                        const Assignment* assignment = findAssignment(assignmentId);
                        
                        if (assignment && assignment->getSubjectId() == mySubjects[s].getId()) {//относитс я ли к этому предмету
                            if (!foundForSubject) {
                                foundForSubject = true;
                                foundAny = true;
                            }
                            
                            cout << "  Студент: " << student->getName() << " (ID: " << student->getId() << ")" << endl;
                            cout << "    Задание: " << assignment->getTitle() << " (ID: " << assignment->getId() << ")" << endl;
                            cout << "    Статус: " << (gradeBook.isApproved(student->getId(), assignmentId) ? "Подтверждено" : "Ожидает проверки") << endl;
                            if (gradeBook.isApproved(student->getId(), assignmentId)) {
                                int grade = gradeBook.getGrade(student->getId(), assignmentId);
                                if (grade != -1) {
                                    cout << "    Оценка: " << grade << endl;
                                }
                            }
                            cout << endl;
                        }
                    }
                }
            }
            
            if (!foundForSubject) {
                cout << "  Нет сданных заданий по этому предмету" << endl;
            }
        }
        
        delete[] mySubjects;
        
        if (!foundAny) {
            cout << "Нет сданных заданий для проверки" << endl;
        }
    }
    
    void exportSubjectResultsToFile(int subjectId, const string& filename) const {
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
    
    void addStudentFromInput() {//от суперпользователя
        string name;
        cout << "Введите имя студента: ";
        cin.ignore();
        getline(cin, name);
        
        addPerson(new Student(name, nextPersonId++));
        cout << "Студент добавлен успешно!" << endl;
    }
    
    void addTeacherFromInput() {
        string name;
        cout << "Введите имя преподавателя: ";
        cin.ignore();
        getline(cin, name);
        
        addPerson(new Teacher(name, nextPersonId++));
        cout << "Преподаватель добавлен успешно!" << endl;
    }
    
    void addSubjectFromInput() {
        string name;
        cout << "Введите название предмета: ";
        cin.ignore();
        getline(cin, name);
        
        addSubject(Subject(nextSubjectId++, name));
        cout << "Предмет добавлен успешно!" << endl;
    }
 
    void teacherAddAssignmentFromInput(int teacherId) {//создать задание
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
 
        bool validSubject = false;//задание у этого преподавателя?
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
   
    void teacherEnrollStudentFromInput(int teacherId) {//регистрация студена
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
        
        bool validSubject = false;//принадлежит преподавателю?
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

        if (!findStudent(studentId)) {//сущ ли студент
            cout << "Ошибка: Студент с ID " << studentId << " не найден!" << endl;
            return;
        }
        
        if (teacherEnrollStudent(teacherId, studentId, subjectId)) {
            cout << "Студент успешно записан на предмет!" << endl;
        } else {
            cout << "Ошибка: Не удалось записать студента на предмет!" << endl;
        }
    }
    
    bool checkAndCreateIfNotExists(int& id, const string& type) {//сущ ли айди
        bool exists = false;
        
        if (type == "student") {
            exists = (findStudent(id) != nullptr);
        } else if (type == "teacher") {
            exists = (findTeacher(id) != nullptr);
        } else if (type == "subject") {
            exists = (findSubject(id) != nullptr);
        } else if (type == "assignment") {
            exists = (findAssignment(id) != nullptr);
        }
        
        if (!exists) {
            cout << "Ошибка: " << "ID " << id << " не найден!" << endl;
            return false;
        }
        return true;
    }
};

void displaySuperUserMenu(UniversitySystem& system) {
    int choice;
    do {
        cout << "\nМеню суперпользователя" << endl;
        cout << "1. Добавить студента" << endl;
        cout << "2. Добавить преподавателя" << endl;
        cout << "3. Добавить предмет" << endl;
        cout << "4. Привязать преподавателя к предмету" << endl;
        cout << "5. Показать всю информацию" << endl;
        cout << "6. Выгрузить итоги по предмету в файл" << endl;
        cout << "0. Вернуться к выбору роли" << endl;
        cout << "Выберите опцию: ";
        cin >> choice;
        
        switch (choice) {
            case 1: system.addStudentFromInput(); break;
            case 2: system.addTeacherFromInput(); break;
            case 3: system.addSubjectFromInput(); break;
            case 4: {
                int teacherId, subjectId;
                cout << "Введите ID преподавателя: "; cin >> teacherId;
                if (!system.checkAndCreateIfNotExists(teacherId, "teacher")) continue;
                
                cout << "Введите ID предмета: "; cin >> subjectId;
                if (!system.checkAndCreateIfNotExists(subjectId, "subject")) continue;
                
                system.assignTeacherToSubject(teacherId, subjectId);
                break;
            }
            case 5: {
                system.displayAllPeople();
                system.displayAllSubjects();
                system.displayAllAssignments();
                break;
            }
            case 6: {
                int subjectId;
                string filename;
                cout << "Введите ID предмета: "; cin >> subjectId;
                if (!system.checkAndCreateIfNotExists(subjectId, "subject")) continue;
                
                cout << "Введите имя файла для сохранения: "; cin >> filename;
                system.exportSubjectResultsToFile(subjectId, filename);
                break;
            }
            case 0: cout << "Возврат к выбору роли..." << endl; break;
            default: cout << "Неверная опция!" << endl;
        }
    } while (choice != 0);
}

void displayTeacherMenu(UniversitySystem& system) {
    int teacherId;
    cout << "Введите ваш ID преподавателя: ";
    cin >> teacherId;
    
    if (!system.findTeacher(teacherId)) {
        cout << "Ошибка: Преподаватель с таким ID не найден!" << endl;
        return;
    }
    
    int choice;
    do {
        cout << "\nМеню преподавателя" << endl;
        cout << "1. Показать мои предметы" << endl;
        cout << "2. Показать задания по моим предметам" << endl;
        cout << "3. Создать задание для моего предмета" << endl;
        cout << "4. Зарегистрировать студента на мой предмет" << endl;
        cout << "5. Показать студентов на моем предмете" << endl;
        cout << "6. Подтвердить/отклонить задание студента" << endl;
        cout << "0. Вернуться к выбору роли" << endl;
        cout << "Выберите опцию: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                system.displayTeacherSubjects(teacherId);
                break;
            case 2:
                system.displayTeacherAssignments(teacherId);
                break;
            case 3:
                system.teacherAddAssignmentFromInput(teacherId);
                break;
            case 4:
                system.teacherEnrollStudentFromInput(teacherId);
                break;
            case 5: {
                int subjectId;
                cout << "Введите ID предмета: "; cin >> subjectId;
                system.displayStudentsForTeacherSubject(teacherId, subjectId);
                break;
            }
            case 6: {
                int studentId, assignmentId, action, grade;
                
                cout << "Введите ID студента: "; 
                cin >> studentId;
                
                if (!system.checkAndCreateIfNotExists(studentId, "student")) {
                    cout << "Пожалуйста, проверьте ID студента и попробуйте снова." << endl;
                    continue;
                }
                
                system.displayStudentSubmissionsForTeacher(teacherId, studentId);
                
                cout << "\nВведите ID задания для подтверждения/отклонения: "; 
                cin >> assignmentId;
                
                if (!system.checkAndCreateIfNotExists(assignmentId, "assignment")) {
                    cout << "Пожалуйста, проверьте ID задания и попробуйте снова." << endl;
                    continue;
                }
                
                if (!system.hasStudentSubmittedAssignment(studentId, assignmentId)) {
                    cout << "Ошибка: Студент еще не сдал это задание!" << endl;
                    cout << "Сначала студент должен сдать задание через меню студента." << endl;
                    continue;
                }
                
                Assignment* assignment = system.findAssignment(assignmentId);
                Subject* subject = system.findSubject(assignment->getSubjectId());
                if (!subject || subject->getTeacherId() != teacherId) {
                    cout << "Ошибка: Это задание не относится к вашим предметам!" << endl;
                    continue;
                }
                
                cout << "Подтвердить (1) или Отклонить (2)? "; 
                cin >> action;
                if (action == 1) {
                    cout << "Введите оценку: "; 
                    cin >> grade;
                    system.teacherApproveAssignment(teacherId, studentId, assignmentId, grade);
                } else if (action == 2) {
                    system.teacherRejectAssignment(teacherId, studentId, assignmentId);
                } else {
                    cout << "Неверный выбор действия!" << endl;
                }
                break;
            }
            case 0: cout << "Возврат к выбору роли..." << endl; break;
            default: cout << "Неверная опция!" << endl;
        }
    } while (choice != 0);
}

void displayStudentMenu(UniversitySystem& system) {
    int studentId;
    cout << "Введите ваш ID студента: ";
    cin >> studentId;
    
    if (!system.findStudent(studentId)) {
        cout << "Ошибка: Студент с таким ID не найден!" << endl;
        return;
    }
    
    int choice;
    do {
        cout << "\nМеню студента" << endl;
        cout << "1. Показать мои сданные задания" << endl;
        cout << "2. Сдать задание" << endl;
        cout << "3. Записаться на доклад" << endl;
        cout << "4. Отменить запись на доклад" << endl;
        cout << "0. Вернуться к выбору роли" << endl;
        cout << "Выберите опцию: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                system.displayStudentSubmissions(studentId);
                break;
            case 2: {
                int assignmentId;
                cout << "Введите ID задания: "; 
                cin >> assignmentId;
                if (!system.checkAndCreateIfNotExists(assignmentId, "assignment")) continue;
                system.studentSubmitAssignment(studentId, assignmentId);
                break;
            }
            case 3: {
                int assignmentId;
                cout << "Введите ID задания (доклада): "; 
                cin >> assignmentId;
                if (!system.checkAndCreateIfNotExists(assignmentId, "assignment")) continue;
                system.enrollStudentInReport(studentId, assignmentId);
                break;
            }
            case 4: {
                int assignmentId;
                cout << "Введите ID задания (доклада): "; 
                cin >> assignmentId;
                if (!system.checkAndCreateIfNotExists(assignmentId, "assignment")) continue;
                system.studentDropReport(studentId, assignmentId);
                break;
            }
            case 0: cout << "Возврат к выбору роли..." << endl; break;
            default: cout << "Неверная опция!" << endl;
        }
    } while (choice != 0);
}

void displayRoleSelection(UniversitySystem& system) {
    int choice;
    do {
        cout << "\nАвторизация" << endl;
        cout << "1. Суперпользователь" << endl;
        cout << "2. Преподаватель" << endl;
        cout << "3. Студент" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите роль: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                displaySuperUserMenu(system);
                break;
            case 2:
                displayTeacherMenu(system);
                break;
            case 3:
                displayStudentMenu(system);
                break;
            case 0:
                break;
            default:
                cout << "Неверная опция!" << endl;
        }
    } while (choice != 0);
}

int main() {
    UniversitySystem system;
    displayRoleSelection(system);
    return 0;
}