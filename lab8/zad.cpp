
#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>
#include <limits>

using namespace std;

struct Student {
    char fio[100];
    char phone[25];
    char group[20];
    int marks[3];
};

// Ввод студента
Student inputStudent() {
    Student s{};

    cout << "ФИО: ";
    cin.getline(s.fio, 100);

    cout << "Телефон: ";
    cin.getline(s.phone, 25);

    cout << "Группа: ";
    cin.getline(s.group, 20);

    cout << "3 оценки (через пробел): ";
    cin >> s.marks[0] >> s.marks[1] >> s.marks[2];

    cin.ignore(1000, '\n');
    return s;
}

// Создание файла
void createFile(const char* fname, int n) {
    FILE* f = nullptr;

    if (fopen_s(&f, fname, "wb") != 0 || f == nullptr) {
        cout << "Ошибка создания файла!\n";
        return;
    }

    for (int i = 0; i < n; i++) {
        cout << "\nСтудент " << i + 1 << ":\n";

        Student s = inputStudent();

        if (fwrite(&s, sizeof(Student), 1, f) != 1) {
            cout << "Ошибка записи студента!\n";
            break;
        }
    }

    fclose(f);
}

// Вывод файла
void printFile(const char* fname) {
    FILE* f = nullptr;

    if (fopen_s(&f, fname, "rb") != 0 || f == nullptr) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    Student s;
    int i = 1;

    while (fread(&s, sizeof(Student), 1, f) == 1) {
        double avg =
            (s.marks[0] + s.marks[1] + s.marks[2]) / 3.0;

        cout << i++ << ". "
            << s.fio << " | "
            << s.phone << " | "
            << s.group << " | оценки: "
            << s.marks[0] << " "
            << s.marks[1] << " "
            << s.marks[2]
            << " (средний балл: " << avg << ")\n";
    }

    if (ferror(f)) {
        cout << "Ошибка чтения файла!\n";
    }

    fclose(f);
}

// Проверка условия удаления
bool shouldDelete(const Student& s,
    const char* grp,
    double minAvg) {

    double avg =
        (s.marks[0] + s.marks[1] + s.marks[2]) / 3.0;

    return strcmp(s.group, grp) == 0 && avg < minAvg;
}

// Проверка фамилии
bool hasSurname(const Student& s, const char* surname) {
    size_t len = strlen(surname);
    size_t fioLen = strlen(s.fio);

    if (len == 0 || fioLen < len) {
        return false;
    }

    return strncmp(s.fio, surname, len) == 0 &&
        (s.fio[len] == ' ' || s.fio[len] == '\0');
}

// Замена исходного файла временным
bool replaceFile(const char* fname) {
    if (remove(fname) != 0) {
        cout << "Ошибка удаления старого файла!\n";
        remove("temp.dat");
        return false;
    }

    if (rename("temp.dat", fname) != 0) {
        cout << "Ошибка переименования временного файла!\n";
        return false;
    }

    return true;
}

// Удаление студентов
void deleteStudents(const char* fname,
    const char* grp,
    double minAvg) {

    FILE* in = nullptr;
    FILE* out = nullptr;

    if (fopen_s(&in, fname, "rb") != 0 || in == nullptr) {
        cout << "Ошибка открытия исходного файла!\n";
        return;
    }

    if (fopen_s(&out, "temp.dat", "wb") != 0 || out == nullptr) {
        cout << "Ошибка создания временного файла!\n";
        fclose(in);
        return;
    }

    Student s;
    bool success = true;
    int deleted = 0;

    while (fread(&s, sizeof(Student), 1, in) == 1) {

        if (shouldDelete(s, grp, minAvg)) {
            deleted++;
        }
        else {
            if (fwrite(&s, sizeof(Student), 1, out) != 1) {
                success = false;
                break;
            }
        }
    }

    if (ferror(in)) {
        success = false;
    }

    fclose(in);

    if (fclose(out) != 0) {
        success = false;
    }

    if (!success) {
        cout << "Ошибка обработки файла!\n";
        remove("temp.dat");
        return;
    }

    if (replaceFile(fname)) {
        cout << "Удалено студентов: " << deleted << "\n";
    }
}

// Добавление студента после фамилии
void addAfterSurname(const char* fname,
    const char* surname,
    const Student& add) {

    FILE* in = nullptr;
    FILE* out = nullptr;

    if (fopen_s(&in, fname, "rb") != 0 || in == nullptr) {
        cout << "Ошибка открытия исходного файла!\n";
        return;
    }

    if (fopen_s(&out, "temp.dat", "wb") != 0 || out == nullptr) {
        cout << "Ошибка создания временного файла!\n";
        fclose(in);
        return;
    }

    Student s;
    bool added = false;
    bool success = true;

    while (fread(&s, sizeof(Student), 1, in) == 1) {

        if (fwrite(&s, sizeof(Student), 1, out) != 1) {
            success = false;
            break;
        }

        if (!added && hasSurname(s, surname)) {

            if (fwrite(&add, sizeof(Student), 1, out) != 1) {
                success = false;
                break;
            }

            added = true;
        }
    }

    if (ferror(in)) {
        success = false;
    }

    fclose(in);

    if (fclose(out) != 0) {
        success = false;
    }

    if (!success) {
        cout << "Ошибка обработки файла!\n";
        remove("temp.dat");
        return;
    }

    if (!added) {
        cout << "Студент с такой фамилией не найден!\n";
        remove("temp.dat");
        return;
    }

    if (replaceFile(fname)) {
        cout << "Новый студент успешно добавлен!\n";
    }
}

// Главная функция
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;

    cout << "Количество студентов (не менее 5): ";

    if (!(cin >> n)) {
        cout << "Ошибка ввода количества студентов!\n";
        return 1;
    }

    cin.ignore(1000, '\n');

    if (n < 5) {
        n = 5;
    }

    // Создание файла
    createFile("students.dat", n);

    cout << "\nИсходный файл:\n";
    printFile("students.dat");

    // Удаление студентов
    char grp[20];
    double minAvg;

    cout << "\nГруппа для удаления: ";
    cin.getline(grp, 20);

    cout << "Минимальный средний балл: ";

    if (!(cin >> minAvg)) {
        cout << "Ошибка ввода среднего балла!\n";
        return 1;
    }

    cin.ignore(1000, '\n');

    deleteStudents("students.dat", grp, minAvg);

    cout << "\nПосле удаления:\n";
    printFile("students.dat");

    // Добавление студента
    char surname[50];

    cout << "\nФамилия, после которой добавить студента: ";
    cin.getline(surname, 50);

    cout << "\nДанные нового студента:\n";

    Student newSt = inputStudent();

    addAfterSurname("students.dat", surname, newSt);

    cout << "\nПосле добавления:\n";
    printFile("students.dat");

    return 0;
}
