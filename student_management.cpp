#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <limits>

using namespace std;

struct Student {
    int   id;
    char  name[50];
    int   age;
    char  department[50];
    float cgpa;
};

const char FILE_NAME[] = "students.dat";

void clearInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showBanner() {
    cout << "\n";
    cout << "  +==========================================+\n";
    cout << "  |    STUDENT MANAGEMENT SYSTEM  v1.0       |\n";
    cout << "  +==========================================+\n";
}

void showMenu() {
    cout << "\n";
    cout << "  +-----------------------------+\n";
    cout << "  |        MAIN MENU            |\n";
    cout << "  |-----------------------------|\n";
    cout << "  |  1. Add Student             |\n";
    cout << "  |  2. Display All Students    |\n";
    cout << "  |  3. Search Student by ID    |\n";
    cout << "  |  4. Update Student          |\n";
    cout << "  |  5. Delete Student          |\n";
    cout << "  |  6. Exit                    |\n";
    cout << "  +-----------------------------+\n";
    cout << "  Enter choice: ";
}

void printStudent(const Student& s) {
    cout << "  +----------------------------------+\n";
    cout << "  | ID         : " << left << setw(20) << s.id         << "|\n";
    cout << "  | Name       : " << left << setw(20) << s.name       << "|\n";
    cout << "  | Age        : " << left << setw(20) << s.age        << "|\n";
    cout << "  | Department : " << left << setw(20) << s.department << "|\n";
    cout << "  | CGPA       : " << left << setw(20) << fixed << setprecision(2) << s.cgpa << "|\n";
    cout << "  +----------------------------------+\n";
}

bool idExists(int id) {
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) return false;
    Student s;
    while (fin.read((char*)&s, sizeof(Student))) {
        if (s.id == id) { fin.close(); return true; }
    }
    fin.close();
    return false;
}

void addStudent() {
    Student s;
    cout << "\n  -- Add New Student --\n";
    cout << "  Enter ID     : ";
    cin  >> s.id;
    if (idExists(s.id)) { cout << "  [!] ID already exists!\n"; return; }
    clearInput();
    cout << "  Enter Name   : "; cin.getline(s.name, 50);
    cout << "  Enter Age    : "; cin >> s.age; clearInput();
    cout << "  Department   : "; cin.getline(s.department, 50);
    cout << "  Enter CGPA   : "; cin >> s.cgpa;

    ofstream fout(FILE_NAME, ios::binary | ios::app);
    if (!fout) { cout << "  [!] File error.\n"; return; }
    fout.write((char*)&s, sizeof(Student));
    fout.close();
    cout << "  [OK] Student added successfully!\n";
}

void displayAll() {
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) { cout << "  [!] No records found.\n"; return; }
    Student s;
    int count = 0;
    cout << "\n  -- All Student Records --\n";
    while (fin.read((char*)&s, sizeof(Student))) { printStudent(s); count++; }
    fin.close();
    if (count == 0) cout << "  [!] No students in database.\n";
    else cout << "  Total records: " << count << "\n";
}

void searchStudent() {
    int id;
    cout << "\n  Enter Student ID to search: "; cin >> id;
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) { cout << "  [!] No records found.\n"; return; }
    Student s; bool found = false;
    while (fin.read((char*)&s, sizeof(Student))) {
        if (s.id == id) { cout << "\n  -- Student Found --\n"; printStudent(s); found = true; break; }
    }
    fin.close();
    if (!found) cout << "  [!] Student ID " << id << " not found.\n";
}

void updateStudent() {
    int id;
    cout << "\n  Enter Student ID to update: "; cin >> id;
    fstream file(FILE_NAME, ios::binary | ios::in | ios::out);
    if (!file) { cout << "  [!] No records found.\n"; return; }
    Student s; bool found = false;
    while (file.read((char*)&s, sizeof(Student))) {
        if (s.id == id) {
            found = true;
            cout << "\n  Current record:\n"; printStudent(s);
            clearInput();
            cout << "  New Name       : "; cin.getline(s.name, 50);
            cout << "  New Age        : "; cin >> s.age; clearInput();
            cout << "  New Department : "; cin.getline(s.department, 50);
            cout << "  New CGPA       : "; cin >> s.cgpa;
            file.seekp(-(long)sizeof(Student), ios::cur);
            file.write((char*)&s, sizeof(Student));
            cout << "  [OK] Record updated successfully!\n";
            break;
        }
    }
    file.close();
    if (!found) cout << "  [!] Student ID " << id << " not found.\n";
}

void deleteStudent() {
    int id;
    cout << "\n  Enter Student ID to delete: "; cin >> id;
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) { cout << "  [!] No records found.\n"; return; }
    ofstream fout("temp.dat", ios::binary);
    Student s; bool found = false;
    while (fin.read((char*)&s, sizeof(Student))) {
        if (s.id == id) { found = true; cout << "  [OK] Student ID " << id << " deleted.\n"; }
        else fout.write((char*)&s, sizeof(Student));
    }
    fin.close(); fout.close();
    remove(FILE_NAME); rename("temp.dat", FILE_NAME);
    if (!found) cout << "  [!] Student ID " << id << " not found.\n";
}

int main() {
    showBanner();
    int choice;
    do {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 1: addStudent();    break;
            case 2: displayAll();    break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "\n  Goodbye! Data saved.\n\n"; break;
            default: cout << "  [!] Invalid choice.\n";
        }
    } while (choice != 6);
    return 0;
}
