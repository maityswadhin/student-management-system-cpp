#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure to store student data
struct Student {
    int roll;
    string name;
    int age;
    string course;
    float marks;
};

// Function to load all students from file
vector<Student> loadStudents() {
    vector<Student> students;
    ifstream file("students.txt");

    Student s;
    while (file >> s.roll >> s.name >> s.age >> s.course >> s.marks) {
        students.push_back(s);
    }

    file.close();
    return students;
}

// Function to save all students to file
void saveStudents(vector<Student>& students) {
    ofstream file("students.txt");

    for (auto s : students) {
        file << s.roll << " "
             << s.name << " "
             << s.age << " "
             << s.course << " "
             << s.marks << endl;
    }

    file.close();
}

// Check duplicate roll number
bool isDuplicate(vector<Student>& students, int roll) {
    for (auto s : students) {
        if (s.roll == roll)
            return true;
    }
    return false;
}

// Add student
void addStudent() {
    vector<Student> students = loadStudents();
    Student s;

    cout << "\nEnter Roll Number: ";
    cin >> s.roll;

    if (isDuplicate(students, s.roll)) {
        cout << "Duplicate Roll Number! Entry rejected.\n";
        return;
    }

    cout << "Enter Name: ";
    cin >> s.name;

    cout << "Enter Age: ";
    cin >> s.age;

    cout << "Enter Course: ";
    cin >> s.course;

    cout << "Enter Marks: ";
    cin >> s.marks;

    students.push_back(s);
    saveStudents(students);

    cout << "Student added successfully!\n";
}

// Display students
void displayStudents() {
    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "No records found.\n";
        return;
    }

    for (auto s : students) {
        cout << "\nRoll: " << s.roll
             << "\nName: " << s.name
             << "\nAge: " << s.age
             << "\nCourse: " << s.course
             << "\nMarks: " << s.marks
             << "\nStatus: " << (s.marks >= 40 ? "Pass" : "Fail")
             << "\n----------------------";
    }
}

// Search student
void searchStudent() {
    vector<Student> students = loadStudents();
    int roll;
    cout << "Enter Roll Number to Search: ";
    cin >> roll;

    for (auto s : students) {
        if (s.roll == roll) {
            cout << "\nStudent Found:\n";
            cout << "Name: " << s.name << endl;
            cout << "Marks: " << s.marks << endl;
            return;
        }
    }

    cout << "Student not found.\n";
}

// Update student
void updateStudent() {
    vector<Student> students = loadStudents();
    int roll;
    bool found = false;

    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    for (auto &s : students) {
        if (s.roll == roll) {
            cout << "Enter New Name: ";
            cin >> s.name;

            cout << "Enter New Age: ";
            cin >> s.age;

            cout << "Enter New Course: ";
            cin >> s.course;

            cout << "Enter New Marks: ";
            cin >> s.marks;

            found = true;
            break;
        }
    }

    if (found) {
        saveStudents(students);
        cout << "Student updated successfully!\n";
    } else {
        cout << "Student not found.\n";
    }
}

// Delete student
void deleteStudent() {
    vector<Student> students = loadStudents();
    int roll;
    bool found = false;

    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    vector<Student> newList;

    for (auto s : students) {
        if (s.roll != roll)
            newList.push_back(s);
        else
            found = true;
    }

    if (found) {
        saveStudents(newList);
        cout << "Student deleted successfully!\n";
    } else {
        cout << "Student not found.\n";
    }
}

// Sort by marks
void sortByMarks() {
    vector<Student> students = loadStudents();

    sort(students.begin(), students.end(),
         [](Student a, Student b) {
             return a.marks > b.marks;
         });

    cout << "\nStudents Sorted by Marks:\n";
    for (auto s : students) {
        cout << s.name << " - " << s.marks << endl;
    }
}

// Count total students
void countStudents() {
    vector<Student> students = loadStudents();
    cout << "Total Students: " << students.size() << endl;
}

// Show topper
void showTopper() {
    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "No students available.\n";
        return;
    }

    Student topper = students[0];

    for (auto s : students) {
        if (s.marks > topper.marks)
            topper = s;
    }

    cout << "\nTopper Details:\n";
    cout << "Name: " << topper.name << endl;
    cout << "Marks: " << topper.marks << endl;
}

// Main menu
int main() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Sort by Marks\n";
        cout << "7. Count Total Students\n";
        cout << "8. Show Topper\n";
        cout << "9. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: sortByMarks(); break;
            case 7: countStudents(); break;
            case 8: showTopper(); break;
            case 9: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while(choice != 9);

    return 0;
}
