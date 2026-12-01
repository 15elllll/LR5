#include "Menu.h"
#include <iostream>

using namespace std;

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
            case 1: system.displayTeacherSubjects(teacherId); break;
            case 2: system.displayTeacherAssignments(teacherId); break;
            case 3: system.teacherAddAssignmentFromInput(teacherId); break;
            case 4: system.teacherEnrollStudentFromInput(teacherId); break;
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
            case 1: system.displayStudentSubmissions(studentId); break;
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
            case 1: displaySuperUserMenu(system); break;
            case 2: displayTeacherMenu(system); break;
            case 3: displayStudentMenu(system); break;
            case 0: break;
            default: cout << "Неверная опция!" << endl;
        }
    } while (choice != 0);
}

