#include <iostream>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>

using namespace std;

struct Employee {
    char surname[50];
    char initials[10];
    char position[50];
    int hireYear;
    double salary;
};

void inputEmployee(Employee& emp) {
    cout << "Прізвище: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(emp.surname, sizeof(emp.surname));
    cout << "Ініціали: ";
    cin.getline(emp.initials, sizeof(emp.initials));
    cout << "Посада: ";
    cin.getline(emp.position, sizeof(emp.position));

    while (true) {
        cout << "Рік прийому на роботу: ";
        if (cin >> emp.hireYear && emp.hireYear > 1900 && emp.hireYear <= 2100) break;
        cout << "Невірне значення року, спробуйте ще раз.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    while (true) {
        cout << "Оклад: ";
        if (cin >> emp.salary && emp.salary >= 0) break;
        cout << "Невірне значення окладу, спробуйте ще раз.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

bool addEmployeeToFile(const string& filename, const Employee& emp) {
    ofstream fout(filename, ios::binary | ios::app);
    if (!fout) {
        cerr << "Помилка відкриття файлу для додавання.\n";
        return false;
    }
    fout.write(reinterpret_cast<const char*>(&emp), sizeof(emp));
    fout.close();
    return true;
}

bool deleteEmployeeFromFile(const string& filename, const string& surname) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cerr << "Помилка відкриття файлу для читання.\n";
        return false;
    }
    string tempFile = "temp.dat";
    ofstream fout(tempFile, ios::binary);
    if (!fout) {
        cerr << "Помилка створення тимчасового файлу.\n";
        fin.close();
        return false;
    }

    Employee emp;
    bool found = false;
    while (fin.read(reinterpret_cast<char*>(&emp), sizeof(emp))) {
        if (surname != emp.surname) {
            fout.write(reinterpret_cast<char*>(&emp), sizeof(emp));
        } else {
            found = true;
        }
    }
    fin.close();
    fout.close();

    if (!found) {
        cout << "Службовець з прізвищем \"" << surname << "\" не знайдений.\n";
        remove(tempFile.c_str());
        return false;
    }

    remove(filename.c_str());
    rename(tempFile.c_str(), filename.c_str());
    return true;
}

bool editEmployeeInFile(const string& filename, const string& surname) {
    fstream fio(filename, ios::binary | ios::in | ios::out);
    if (!fio) {
        cerr << "Помилка відкриття файлу для редагування.\n";
        return false;
    }

    Employee emp;
    bool found = false;
    while (fio.read(reinterpret_cast<char*>(&emp), sizeof(emp))) {
        if (surname == emp.surname) {
            cout << "Знайдено службовця:\n";
            cout << "Прізвище: " << emp.surname << "\nІніціали: " << emp.initials << "\nПосада: " << emp.position 
                 << "\nРік прийому: " << emp.hireYear << "\nОклад: " << emp.salary << "\n\nВведіть нові дані:\n";

            Employee newEmp;
            inputEmployee(newEmp);

            fio.seekp(-static_cast<int>(sizeof(emp)), ios::cur);
            fio.write(reinterpret_cast<const char*>(&newEmp), sizeof(newEmp));
            found = true;
            break;
        }
    }
    fio.close();

    if (!found) {
        cout << "Службовець з прізвищем \"" << surname << "\" не знайдений.\n";
        return false;
    }
    return true;
}

void printEmployee(const Employee& emp) {
    cout << "Прізвище: " << emp.surname << ", Ініціали: " << emp.initials << ", Посада: " << emp.position
         << ", Рік прийому: " << emp.hireYear << ", Оклад: " << emp.salary << "\n";
}

bool printEmployeeBySurname(const string& filename, const string& surname) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cerr << "Помилка відкриття файлу для читання.\n";
        return false;
    }
    Employee emp;
    bool found = false;
    while (fin.read(reinterpret_cast<char*>(&emp), sizeof(emp))) {
        if (surname == emp.surname) {
            printEmployee(emp);
            found = true;
            break;
        }
    }
    fin.close();

    if (!found) {
        cout << "Службовець з прізвищем \"" << surname << "\" не знайдений.\n";
        return false;
    }
    return true;
}

vector<Employee> readAllEmployees(const string& filename) {
    vector<Employee> employees;
    ifstream fin(filename, ios::binary);
    if (!fin) return employees;
    Employee emp;
    while (fin.read(reinterpret_cast<char*>(&emp), sizeof(emp))) {
        employees.push_back(emp);
    }
    fin.close();
    return employees;
}

bool writeAllEmployees(const string& filename, const vector<Employee>& employees) {
    ofstream fout(filename, ios::binary | ios::trunc);
    if (!fout) {
        cerr << "Помилка відкриття файлу для запису.\n";
        return false;
    }
    for (const auto& emp : employees) {
        fout.write(reinterpret_cast<const char*>(&emp), sizeof(emp));
    }
    fout.close();
    return true;
}

bool cmpBySurname(const Employee& a, const Employee& b) {
    return strcmp(a.surname, b.surname) < 0;
}

bool cmpBySalary(const Employee& a, const Employee& b) {
    return a.salary < b.salary;
}

bool cmpByHireYear(const Employee& a, const Employee& b) {
    return a.hireYear < b.hireYear;
}

void sortEmployees(const string& filename) {
    vector<Employee> employees = readAllEmployees(filename);
    if (employees.empty()) {
        cout << "Файл порожній або не знайдено записів.\n";
        return;
    }

    cout << "Сортувати за:\n1 - Прізвище\n2 - Оклад\n3 - Рік прийому\nВаш вибір: ";
    int choice;
    cin >> choice;

    switch (choice) {
        case 1:
            sort(employees.begin(), employees.end(), cmpBySurname);
            break;
        case 2:
            sort(employees.begin(), employees.end(), cmpBySalary);
            break;
        case 3:
            sort(employees.begin(), employees.end(), cmpByHireYear);
            break;
        default:
            cout << "Невірний вибір.\n";
            return;
    }

    if (writeAllEmployees(filename, employees))
        cout << "Сортування виконано.\n";
}

void menu() {
    string filename;
    bool fileOpened = false;

    while (true) {
        cout << "\nМеню:\n"
             << "1. Ввести ім'я файлу\n"
             << "2. Додати службовця\n"
             << "3. Вилучити службовця за прізвищем\n"
             << "4. Редагувати службовця за прізвищем\n"
             << "5. Сортувати файл\n"
             << "6. Пошук службовця за прізвищем\n"
             << "0. Вихід\n"
             << "Ваш вибір: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Введіть ім'я файлу: ";
                cin >> filename;
                fileOpened = true;
                break;
            case 2:
                if (!fileOpened) {
                    cout << "Спочатку введіть ім'я файлу (пункт 1).\n";
                    break;
                }
                {
                    Employee emp;
                    cout << "Введіть дані нового службовця:\n";
                    inputEmployee(emp);
                    if (addEmployeeToFile(filename, emp))
                        cout << "Службовець доданий.\n";
                }
                break;
            case 3:
                if (!fileOpened) {
                    cout << "Спочатку введіть ім'я файлу (пункт 1).\n";
                    break;
                }
                {
                    cout << "Введіть прізвище службовця для вилучення: ";
                    string s;
                    cin >> s;
                    deleteEmployeeFromFile(filename, s);
                }
                break;
            case 4:
                if (!fileOpened) {
                    cout << "Спочатку введіть ім'я файлу (пункт 1).\n";
                    break;
                }
                {
                    cout << "Введіть прізвище службовця для редагування: ";
                    string s;
                    cin >> s;
                    editEmployeeInFile(filename, s);
                }
                break;
            case 5:
                if (!fileOpened) {
                    cout << "Спочатку введіть ім'я файлу (пункт 1).\n";
                    break;
                }
                sortEmployees(filename);
                break;
            case 6:
                if (!fileOpened) {
                    cout << "Спочатку введіть ім'я файлу (пункт 1).\n";
                    break;
                }
                {
                    cout << "Введіть прізвище для пошуку: ";
                    string s;
                    cin >> s;
                    printEmployeeBySurname(filename, s);
                }
                break;
            case 0:
                cout << "Вихід з програми.\n";
                return;
            default:
                cout << "Невірний вибір, спробуйте ще раз.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

int main() {
    menu();
    return 0;
}