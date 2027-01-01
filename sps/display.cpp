// ============================================================================
// File        : display.cpp
// Programmers : AFIQ BIN AHMAD FAIZUL (2601691), <Zara808 (25203660)>,<NUR IRFAN BIN JAINOL (26104736)>, <CHUNG CHUN XI (26103983)>
// Purpose     : All screen output (menus, tables and reports).
// ============================================================================
#include "student.h"
#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

// Programmers: <names>
// Purpose: Show the welcome banner.
void displayWelcome() {
    cout << "============================================================\n";
    cout << "   STUDENT ACADEMIC PERFORMANCE MANAGEMENT SYSTEM\n";
    cout << "   EEE123 - Computer Programming for Engineers (Mini Project)\n";
    cout << "============================================================\n";
}

// Programmers: <names>
// Purpose: Show the goodbye message.
void displayGoodbye() {
    cout << "\nThank you for using the system. Goodbye!\n";
}

// Programmers: <names>
// Purpose: Show the main menu.
void displayMenu() {
    cout << "\n================== MAIN MENU ==================\n";
    cout << " 1. Display all students\n";
    cout << " 2. Add a student\n";
    cout << " 3. Delete a student\n";
    cout << " 4. Search student by matric number\n";
    cout << " 5. Sort students by CGPA (high to low)\n";
    cout << " 6. Show best and worst student\n";
    cout << " 7. Show class mean and summary\n";
    cout << " 8. Save and exit\n";
    cout << "===============================================\n";
}

// Programmers: <names>
// Purpose: Display all students in a table with their CGPA and class.
void displayAllStudents(const vector<Student>& students) {
    cout << "\n--- All Students ---\n";
    if (students.empty()) {
        cout << "  No student records available.\n";
        return;
    }
    cout << left << setw(5) << "No" << setw(12) << "Matric" << setw(24) << "Name"
         << right << setw(9) << "Courses" << setw(8) << "CGPA" << "  "
         << left << "Class\n";
    cout << string(70, '-') << "\n";
    for (size_t i = 0; i < students.size(); i++) {
        cout << left << setw(5) << (i + 1) << setw(12) << students[i].matric
             << setw(24) << students[i].name
             << right << setw(9) << students[i].courses.size()
             << setw(8) << fixed << setprecision(2) << students[i].cgpa << "  "
             << left << getClassification(students[i].cgpa) << "\n";
    }
    cout << string(70, '-') << "\n";
    cout << "Total students: " << students.size() << "\n";
}

// Programmers: <names>
// Purpose: Display the full details (courses and CGPA) of one student.
void displayStudentDetails(const Student& s) {
    cout << "\nMatric : " << s.matric << "\nName   : " << s.name << "\n";
    cout << left << setw(12) << "Course" << right << setw(10) << "Credits"
         << setw(8) << "Grade" << "\n";
    cout << string(30, '-') << "\n";
    for (size_t i = 0; i < s.courses.size(); i++) {
        cout << left << setw(12) << s.courses[i].code << right << setw(10)
             << s.courses[i].creditHours << setw(8) << fixed << setprecision(2)
             << s.courses[i].gradePoint << "\n";
    }
    cout << string(30, '-') << "\n";
    cout << "CGPA   : " << fixed << setprecision(2) << s.cgpa
         << "  (" << getClassification(s.cgpa) << ")\n";
}

// Programmers: <NUR IRFAN BIN JAINOL (26104736)>
// Purpose: List every student whose CGPA equals the given value (handles ties).
void displayStudentsWithCGPA(const vector<Student>& students, double cgpa) {
    for (size_t i = 0; i < students.size(); i++) {
        if (fabs(students[i].cgpa - cgpa) < 1e-6) {
            cout << "   - " << students[i].name << " (" << students[i].matric << ")\n";
        }
    }
}

// Programmers: AFIQ BIN AHMAD FAIZUL (26101691)
// Purpose: Display the best and worst student (all tied students are shown).
void displayBestWorst(const vector<Student>& students) {
    cout << "\n--- Best and Worst Student ---\n";
    int best  = findBestStudent(students);
    int worst = findWorstStudent(students);
    if (best < 0 || worst < 0) {
        cout << "  No student records available.\n";
        return;
    }
    cout << fixed << setprecision(2);
    cout << "Best student(s)  - CGPA " << students[best].cgpa << ":\n";
    displayStudentsWithCGPA(students, students[best].cgpa);//
    cout << "Worst student(s) - CGPA " << students[worst].cgpa << ":\n";
    displayStudentsWithCGPA(students, students[worst].cgpa);
}

// Programmers: AFIQ BIN AHMAD FAIZUL (26101691)
// Purpose: Display class mean CGPA and the number of students per class. for the 7th menu option
void displaySummary(const vector<Student>& students) {
    cout << "\n--- Class Summary ---\n";
    if (students.empty()) {
        cout << "  No student records available.\n";
        return;
    }
    int counts[NUM_CLASSES] = {0};
    for (size_t i = 0; i < students.size(); i++)
        counts[getClassIndex(students[i].cgpa)]++;

    cout << fixed << setprecision(2);
    cout << "Number of students : " << students.size() << "\n";
    cout << "Mean CGPA          : " << calculateMean(students) << "\n";
    cout << "Highest CGPA       : " << students[findBestStudent(students)].cgpa << "\n";
    cout << "Lowest CGPA        : " << students[findWorstStudent(students)].cgpa << "\n";
    cout << "\nPerformance classes:\n";
    for (int i = 0; i < NUM_CLASSES; i++)
        cout << "  " << left << setw(12) << CLASS_LABELS[i] << ": " << counts[i] << "\n";
}
