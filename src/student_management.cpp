#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
using namespace std;

// Student Class
class Student {
public:
    int rollNo;
    char name[50];
    char department[50];
    float marks;

    void input() {
        cout << "Enter Roll No: ";
        cin >> rollNo;
        cin.ignore(); // clear input buffer
        cout << "Enter Name: ";
        cin.getline(name, 50);
        cout << "Enter Department: ";
        cin.getline(department, 50);
        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display() const {
        cout << left << setw(10) << rollNo
             << setw(20) << name
             << setw(15) << department
             << setw(10) << marks << endl;
    }
};

// Function to add student
void addStudent() {
    Student s;
    ofstream file("students.txt", ios::app | ios::binary);
    s.input();
    file.write((char*)&s, sizeof(s));
    file.close();
    cout << "✅ Student added successfully!\n";
}

// Function to display all students
void displayStudents() {
    Student s;
    ifstream file("students.txt", ios::in | ios::binary);
    if (!file) {
        cout << "⚠️ No student records found!\n";
        return;
    }

    cout << left << setw(10) << "RollNo"
         << setw(20) << "Name"
         << setw(15) << "Department"
         << setw(10) << "Marks" << endl;
    cout << "----------------------------------------------------------\n";

    while (file.read((char*)&s, sizeof(s))) {
        s.display();
    }
    file.close();
}

// Function to search student by rollNo
void searchStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "Enter Roll No to search: ";
    cin >> roll;

    ifstream file("students.txt", ios::in | ios::binary);
    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            cout << "\n✅ Student Found:\n";
            cout << left << setw(10) << "RollNo"
                 << setw(20) << "Name"
                 << setw(15) << "Department"
                 << setw(10) << "Marks" << endl;
            cout << "----------------------------------------------------------\n";
            s.display();
            found = true;
            break;
        }
    }
    file.close();

    if (!found) cout << "❌ Student not found!\n";
}

// Function to update student
void updateStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "Enter Roll No to update: ";
    cin >> roll;

    fstream file("students.txt", ios::in | ios::out | ios::binary);
    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            cout << "✅ Current Details:\n";
            s.display();

            cout << "\nEnter New Details:\n";
            s.input();

            std::streamoff pos = -static_cast<std::streamoff>(sizeof(s));
            file.seekp(pos, ios::cur); // move back one record
            file.write((char*)&s, sizeof(s));

            cout << "✅ Student updated successfully!\n";
            found = true;
            break;
        }
    }
    file.close();

    if (!found) cout << "❌ Student not found!\n";
}

// Function to delete student
void deleteStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "Enter Roll No to delete: ";
    cin >> roll;

    ifstream file("students.txt", ios::in | ios::binary);
    ofstream temp("temp.txt", ios::out | ios::binary);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            cout << "✅ Student deleted successfully!\n";
            found = true;
        } else {
            temp.write((char*)&s, sizeof(s));
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (!found) cout << "❌ Student not found!\n";
}

// Main Function
int main() {
    int choice;
    do {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "👋 Exiting program...\n"; break;
            default: cout << "❌ Invalid choice! Try again.\n";
        }
    } while (choice != 6);

    return 0;
}
