// ============================================================================
// File        : input.cpp
// Programmers : AFIQ BIN AHMAD FAIZUL (2601691), <Zara808 (25203660)>,<NUR IRFAN BIN JAINOL (26104736)>, <CHUNG CHUN XI (26103983)>
// Purpose     : All user input with validation, plus add/delete student.
// ============================================================================
#include "student.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
using namespace std;

// Programmers:  <CHUNG CHUN XI>
// Purpose: Read one line from the user. Exits cleanly if input is closed.
static string readLine() {
    string line;
    if (!getline(cin, line)) {
        cout << "\nInput closed. Exiting program.\n";
        exit(0);
    }
    return line;
}

// Programmers: <CHUNG CHUN XI>
// Purpose: Ask for an integer between minVal and maxVal. Repeats until valid.
int getValidInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string line = readLine();
        try {
            size_t pos = 0;
            int value = stoi(line, &pos);
            if (pos != line.size()) throw invalid_argument("extra characters");
            if (value < minVal || value > maxVal) {
                cout << "  Please enter a number from " << minVal << " to " << maxVal << ".\n";
                continue;
            }
            return value;
        } catch (...) {
            cout << "  Invalid input. Please enter a whole number.\n";
        }
    }
}

// Programmers:  <CHUNG CHUN XI> <zara808>
// Purpose: Ask for non-empty text that has no '|' or ',' (they are used in the
//          data file). If allowSpaces is false, spaces are rejected too.
string getValidText(const string& prompt, bool allowSpaces) {
    while (true) {
        cout << prompt;
        string text = readLine();
        if (text.empty()) {
            cout << "  Input cannot be empty.\n";
        } else if (text.find('|') != string::npos || text.find(',') != string::npos) {
            cout << "  The characters '|' and ',' are not allowed.\n";
        } else if (!allowSpaces && text.find(' ') != string::npos) {
            cout << "  Spaces are not allowed here.\n";
        } else {
            return text;
        }
    }
}

// Programmers:  <CHUNG CHUN XI>
// Purpose: Ask for a grade letter (A, A-, B+ ...) and return its grade point.
double getValidGrade(const string& prompt) {
    while (true) {
        cout << prompt;
        string letter = readLine();
        bool ok = false;
        double gp = letterToPoint(letter, ok);
        if (ok) return gp;
        cout << "  Invalid grade. Use A, A-, B+, B, B-, C+, C, C-, D+, D or F.\n";
    }
}

// Programmers: <CHUNG CHUN XI>
// Purpose: Ask a yes/no question. Returns true for y/Y, false for n/N.
bool getYesNo(const string& prompt) {
    while (true) {
        cout << prompt << " (y/n): ";
        string answer = readLine();
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        cout << "  Please type y or n.\n";
    }
}

// Programmers:  <CHUG CHUN XI>
// Purpose: Add a new student (matric, name and courses) to the list.
void addStudent(vector<Student>& students) {
    Student s;
    cout << "\n--- Add New Student ---\n";

    s.matric = getValidText("Matric number: ", false);
    if (searchByMatric(students, s.matric) != nullptr) {
        cout << "  A student with this matric number already exists. Cancelled.\n";
        return;
    }
    s.name = getValidText("Student name  : ", true);

    int n = getValidInt("Number of courses (1-" + to_string(MAX_COURSES) + "): ", 1, MAX_COURSES);
    for (int i = 0; i < n; i++) {
        Course c;
        cout << "Course " << (i + 1) << " of " << n << ":\n";
        c.code        = getValidText("  Course code   : ", false);
        c.creditHours = getValidInt("  Credit hours (1-" + to_string(MAX_CREDIT) + "): ", 1, MAX_CREDIT);
        c.gradePoint  = getValidGrade("  Grade (e.g. A-, B+): ");
        s.courses.push_back(c);
    }

    s.cgpa = calculateCGPA(s);
    students.push_back(s);
    cout << "Student added. CGPA = " << fixed << setprecision(2) << s.cgpa << "\n";
}

// Programmers:<CHUNG CHUN XI>
// Purpose: Delete a student chosen by matric number (after confirmation).
void deleteStudent(vector<Student>& students) {
    cout << "\n--- Delete Student ---\n";
    if (students.empty()) {
        cout << "  There are no students to delete.\n";
        return;
    }
    string matric = getValidText("Matric number to delete: ", false);
    Student* p = searchByMatric(students, matric);
    if (p == nullptr) {
        cout << "  Student not found.\n";
        return;
    }
    if (getYesNo("Delete " + p->name + "?")) {
        long index = p - &students[0];            // pointer arithmetic -> position
        students.erase(students.begin() + index);
        cout << "Student deleted.\n";
    } else {
        cout << "Deletion cancelled.\n";
    }
}
