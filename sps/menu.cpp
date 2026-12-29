// ============================================================================
// File        : menu.cpp
// Programmers : AFIQ BIN AHMAD FAIZUL (2601691), <Zara808 (25203660)>, <NUR IRFAN BIN JAINOL (26104736)>, <Name 4 (Matric)>
// Purpose     : Connects the menu choices to the correct functions.
// ============================================================================
#include "student.h"
#include <iostream>
using namespace std;

// Programmers: <NUR IRFAN BIN JAINOL (26104736)>
// Purpose: Ask for a matric number and show that student's details.
void searchAndShowStudent(vector<Student>& students) {
    cout << "\n--- Search Student ---\n";
    if (students.empty()) {
        cout << "  No student records available.\n";
        return;
    }
    string matric = getValidText("Matric number: ", false);
    Student* p = searchByMatric(students, matric);
    if (p == nullptr) cout << "  Student not found.\n";
    else              displayStudentDetails(*p);
}

// Programmers: <names>
// Purpose: Run the task chosen from the main menu.
void runChoice(int choice, vector<Student>& students) {
    switch (choice) {
        case 1: displayAllStudents(students);      break;
        case 2: addStudent(students);              break;
        case 3: deleteStudent(students);           break;
        case 4: searchAndShowStudent(students);    break;
        case 5: sortByCGPA(students);
                cout << "\nStudents sorted by CGPA (high to low).\n";
                displayAllStudents(students);      break;
        case 6: displayBestWorst(students);        break;
        case 7: displaySummary(students);          break;
        case 8: cout << "\nSaving data...\n";      break;
        default: cout << "Invalid choice.\n";      break;
    }
}
