#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdio>
#include <Windows.h>

using namespace std;

struct Student {
    string surname;
    string initials;
    int grades[5];
};

bool CheckStudent(const Student& s, int mode) {
    if (mode == 0) return true; 

    int count2 = 0;
    bool all5 = true;
    bool has3 = false;

    for (int i = 0; i < 5; i++) {
        if (s.grades[i] != 5) all5 = false;
        if (s.grades[i] == 3) has3 = true;
        if (s.grades[i] == 2) count2++;
    }

    if (mode == 1) return all5;
    if (mode == 2) return has3;
    if (mode == 3) return count2 == 1;
    if (mode == 4) return count2 > 1;

    return false;
}

int GetCorrectInt() {
    int val;
    while (!(cin >> val)) {
        cout << "Помилка. Введіть число: ";
        cin.clear(); cin.ignore(1000, '\n');
    }
    return val;
}

Student InputStudent() {
    Student s;
    cout << "  Прізвище: "; cin >> s.surname;
    cout << "  Ініціали: "; cin >> s.initials;
    cout << "  Введіть 5 оцінок: ";
    for (int i = 0; i < 5; i++) {
        do {
            s.grades[i] = GetCorrectInt();
            if (s.grades[i] < 1 || s.grades[i] > 5) cout << "Оцінка 1-5: ";
        } while (s.grades[i] < 1 || s.grades[i] > 5);
    }
    return s;
}

void AppendStudentToFile(const string& filename) {
    ofstream fout(filename, ios::app);
    if (!fout.is_open()) {
        cout << "Помилка відкриття файлу!" << endl;
        return;
    }

    Student s = InputStudent();

    fout << s.surname << " " << s.initials << " ";
    for (int i = 0; i < 5; i++) fout << s.grades[i] << " ";
    fout << endl;

    fout.close();
    cout << "Успішно додано." << endl;
}

void PrintStudents(const string& filename, int mode) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Файл не знайдено або він порожній." << endl;
        return;
    }

    Student s;
    bool found = false;
    cout << "\n--- Результат пошуку ---" << endl;

    while (fin >> s.surname >> s.initials) {
        for (int i = 0; i < 5; i++) fin >> s.grades[i];

        if (CheckStudent(s, mode)) {
            cout << setw(15) << left << s.surname << setw(5) << s.initials << "| ";
            for (int i = 0; i < 5; i++) cout << s.grades[i] << " ";
            cout << endl;
            found = true;
        }
    }

    if (!found) cout << "Записів не знайдено." << endl;
    fin.close();
}

void DeleteFailingStudents(const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Файл не знайдено." << endl;
        return;
    }

    string tempFile = "temp.txt";
    ofstream fout(tempFile);
    Student s;
    int deletedCount = 0;

    while (fin >> s.surname >> s.initials) {
        for (int i = 0; i < 5; i++) fin >> s.grades[i];

        if (CheckStudent(s, 4)) {
            deletedCount++;
        }
        else {
            fout << s.surname << " " << s.initials << " ";
            for (int i = 0; i < 5; i++) fout << s.grades[i] << " ";
            fout << endl;
        }
    }

    fin.close();
    fout.close();

    remove(filename.c_str());
    rename(tempFile.c_str(), filename.c_str());

    cout << "Вилучено студентів: " << deletedCount << endl;
}

void ShowMenu() {
    cout << "\n=== МЕНЮ ===" << endl;
    cout << "1. Додати студента" << endl;
    cout << "2. Показати всіх" << endl;
    cout << "3. Показати відмінників" << endl;
    cout << "4. Показати трійочників" << endl;
    cout << "5. Показати тих, хто має одну '2'" << endl;
    cout << "6. Показати тих, хто має >1 '2'" << endl;
    cout << "7. ВИЛУЧИТИ тих, хто має >1 '2'" << endl;
    cout << "0. Вихід" << endl;
    cout << "Ваш вибір: ";
}

int main() {
    SetConsoleCP(1251); 
    SetConsoleOutputCP(1251);

    string filename;
    cout << "Введіть ім'я файлу (наприклад, base.txt): ";
    cin >> filename;

    int choice;
    do {
        ShowMenu();
        choice = GetCorrectInt();
        switch (choice) {
        case 1: AppendStudentToFile(filename); break;
        case 2: PrintStudents(filename, 0); break; 
        case 3: PrintStudents(filename, 1); break;
        case 4: PrintStudents(filename, 2); break;
        case 5: PrintStudents(filename, 3); break;
        case 6: PrintStudents(filename, 4); break; 
        case 7: DeleteFailingStudents(filename); break;
        case 0: cout << "Вихід..." << endl; break;
        default: cout << "Невірна команда." << endl;
        }
    } while (choice != 0);

    return 0;
}