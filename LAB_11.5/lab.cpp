#pragma execution_character_set("utf-8")
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <Windows.h>

using namespace std;

struct Faculty {
    char name[50];
    char specialties[5][50];
    int specCount;
    double passingScore;
};

struct Record {
    char instName[50];
    char city[50];
    int plan;
    Faculty fac;
};

void InputRecord(Record& r) {
    cin.ignore();
    cout << "Назва інституту: "; cin.getline(r.instName, 50);
    cout << "Місто: "; cin.getline(r.city, 50);
    cout << "План прийому: "; cin >> r.plan;
    cin.ignore();
    cout << "Назва факультету: "; cin.getline(r.fac.name, 50);
    cout << "Кількість спеціальностей (до 5): "; cin >> r.fac.specCount;
    if (r.fac.specCount > 5) r.fac.specCount = 5;
    if (r.fac.specCount < 0) r.fac.specCount = 0;
    cin.ignore();
    for (int i = 0; i < r.fac.specCount; ++i) {
        cout << "  Спеціальність " << i + 1 << ": ";
        cin.getline(r.fac.specialties[i], 50);
    }
    cout << "Прохідний бал: "; cin >> r.fac.passingScore;
}

void CreateFile(const char* fname) {
    ofstream fout(fname, ios::binary);
    if (!fout) return;
    int n;
    cout << "Кількість записів: "; cin >> n;
    for (int i = 0; i < n; i++) {
        Record r;
        cout << "\nЗапис №" << i + 1 << ":\n";
        InputRecord(r);
        fout.write((char*)&r, sizeof(Record));
    }
    fout.close();
}

void AppendFile(const char* fname) {
    ofstream fout(fname, ios::binary | ios::app);
    if (!fout) return;
    int n;
    cout << "Скільки додати записів? "; cin >> n;
    for (int i = 0; i < n; i++) {
        Record r;
        cout << "\nДодатковий запис №" << i + 1 << ":\n";
        InputRecord(r);
        fout.write((char*)&r, sizeof(Record));
    }
    fout.close();
}

void PrintFile(const char* fname) {
    ifstream fin(fname, ios::binary);
    if (!fin) return;
    Record r;
    int i = 1;
    cout << "\n=======================================================================================\n";
    cout << "| № | Інститут             | Місто           | План | Факультет          | Прох. бал |\n";
    cout << "---------------------------------------------------------------------------------------\n";
    while (fin.read((char*)&r, sizeof(Record))) {
        cout << "| " << setw(1) << i++ << " | "
            << setw(20) << left << r.instName << " | "
            << setw(15) << left << r.city << " | "
            << setw(4) << right << r.plan << " | "
            << setw(18) << left << r.fac.name << " | "
            << setw(9) << right << r.fac.passingScore << " |\n";
    }
    cout << "=======================================================================================\n";
    fin.close();
}

void EditRecord(const char* fname, int index) {
    fstream f(fname, ios::binary | ios::in | ios::out);
    if (!f) return;
    f.seekp(index * sizeof(Record), ios::beg);
    Record r;
    cout << "\nВведіть нові дані для запису №" << index + 1 << ":\n";
    InputRecord(r);
    f.write((char*)&r, sizeof(Record));
    f.close();
}

void DeleteRecord(const char* fname, int index) {
    ifstream fin(fname, ios::binary);
    if (!fin) return;
    ofstream fout("temp.dat", ios::binary);
    Record r;
    int i = 0;
    while (fin.read((char*)&r, sizeof(Record))) {
        if (i != index) {
            fout.write((char*)&r, sizeof(Record));
        }
        i++;
    }
    fin.close();
    fout.close();

    (void)remove(fname);
    (void)rename("temp.dat", fname);
}

int GetPolytechnicCities(const char* fname, char cities[][50]) {
    ifstream fin(fname, ios::binary);
    if (!fin) return 0;
    Record r;
    int count = 0;
    while (fin.read((char*)&r, sizeof(Record))) {
        if (strstr(r.instName, "олітех") != nullptr || strstr(r.instName, "ОЛІТЕХ") != nullptr || strstr(r.instName, "Політех") != nullptr) {
            bool exists = false;
            for (int i = 0; i < count; i++) {
                if (strcmp(cities[i], r.city) == 0) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                strcpy_s(cities[count], 50, r.city); 
                count++;
            }
        }
    }
    fin.close();
    return count;
}

int GetBySpecialty(const char* fname, const char* spec, Record results[]) {
    ifstream fin(fname, ios::binary);
    if (!fin) return 0;
    Record r;
    int count = 0;
    while (fin.read((char*)&r, sizeof(Record))) {
        for (int i = 0; i < r.fac.specCount; i++) {
            if (strcmp(r.fac.specialties[i], spec) == 0) {
                results[count++] = r;
                break;
            }
        }
    }
    fin.close();
    return count;
}

bool GetMaxScoreBySpecialty(const char* fname, const char* spec, Record& best) {
    ifstream fin(fname, ios::binary);
    if (!fin) return false;
    Record r;
    bool found = false;
    double maxScore = -1.0;
    while (fin.read((char*)&r, sizeof(Record))) {
        for (int i = 0; i < r.fac.specCount; i++) {
            if (strcmp(r.fac.specialties[i], spec) == 0) {
                if (r.fac.passingScore > maxScore) {
                    maxScore = r.fac.passingScore;
                    best = r;
                    found = true;
                }
                break;
            }
        }
    }
    fin.close();
    return found;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char fname[100];
    cout << "Введіть ім'я файлу (наприклад, univ.dat): ";
    cin >> fname;

    int choice;
    do {
        cout << "\n--- МЕНЮ ---\n";
        cout << "1. Створити файл\n";
        cout << "2. Доповнити файл\n";
        cout << "3. Вивести вміст файлу\n";
        cout << "4. Замінити запис\n";
        cout << "5. Видалити запис\n";
        cout << "6. Запит 1 (Міста з політехнічними інститутами)\n";
        cout << "7. Запит 2 (Інститути та факультети за спеціальністю)\n";
        cout << "8. Запит 3 (Найвищий прохідний бал за спеціальністю)\n";
        cout << "0. Вихід\n";
        cout << "Вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: CreateFile(fname); break;
        case 2: AppendFile(fname); break;
        case 3: PrintFile(fname); break;
        case 4: {
            int idx;
            cout << "Введіть номер запису для заміни (починаючи з 1): ";
            cin >> idx;
            EditRecord(fname, idx - 1);
            break;
        }
        case 5: {
            int idx;
            cout << "Введіть номер запису для видалення (починаючи з 1): ";
            cin >> idx;
            DeleteRecord(fname, idx - 1);
            break;
        }
        case 6: {
            
            auto cities = new char[100][50];
            int count = GetPolytechnicCities(fname, cities);
            if (count > 0) {
                cout << "\nМіста з політехнічними інститутами:\n";
                for (int i = 0; i < count; i++) cout << "- " << cities[i] << "\n";
            }
            else cout << "\nПолітехнічних інститутів не знайдено.\n";
            delete[] cities; 
            break;
        }
        case 7: {
            char spec[50];
            cout << "Введіть спеціальність: ";
            cin.ignore();
            cin.getline(spec, 50);

            
            Record* results = new Record[100];
            int count = GetBySpecialty(fname, spec, results);
            if (count > 0) {
                cout << "\nЗнайдено інститути та факультети:\n";
                for (int i = 0; i < count; i++) {
                    cout << "- " << results[i].instName << ", " << results[i].fac.name << "\n";
                }
            }
            else cout << "\nЗаписів за цією спеціальністю не знайдено.\n";
            delete[] results; 
            break;
        }
        case 8: {
            char spec[50];
            cout << "Введіть спеціальність: ";
            cin.ignore();
            cin.getline(spec, 50);
            Record best;
            if (GetMaxScoreBySpecialty(fname, spec, best)) {
                cout << "\nНайвищий бал:\n";
                cout << "Інститут: " << best.instName << "\n";
                cout << "Факультет: " << best.fac.name << "\n";
                cout << "Місто: " << best.city << "\n";
                cout << "Прохідний бал: " << best.fac.passingScore << "\n";
            }
            else cout << "\nЗаписів за цією спеціальністю не знайдено.\n";
            break;
        }
        case 0: break;
        default: cout << "Невірний вибір.\n";
        }
    } while (choice != 0);

    return 0;
}