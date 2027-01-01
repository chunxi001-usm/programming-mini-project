// ============================================================================
// File        : fileio.cpp
// Programmers : AFIQ BIN AHMAD FAIZUL (2601691), <Zara808 (25203660)>,<NUR IRFAN BIN JAINOL (26104736)>, <CHUNG CHUN XI (26103983)>
// Purpose     : Reading the student data file and saving it back.
// File format : matric|name|numCourses|code,credit,gradePoint|code,credit,gradePoint...
// ============================================================================
#include "student.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

// Programmers: <CHUNG CHUN XI>
// Purpose: Split a string into parts using the given delimiter character.
vector<string> splitString(const string& text, char delimiter) {
    vector<string> parts;
    string item;
    stringstream ss(text);
    while (getline(ss, item, delimiter)) {   
        parts.push_back(item);
    }
    return parts;
}

// Programmers: <CHUNG CHUN XI>
// Purpose: Convert one line of the data file into a Student.
//          Returns false if the line is malformed or has invalid values.
bool parseStudentLine(const string& line, Student& s) {       //to give true or false for it valid
    vector<string> f = splitString(line, '|');
    if (f.size() < 3) return false;     //Al least 3 bcz name, courses, matric number are compulsory,if no then not valid

    try {                               //The catch (...) catches that exception and returns false.
        s.matric = f[0];               //First field is matric number, second is name, third is number of courses, and the rest are course details.
        s.name   = f[1];
        if (s.matric.empty() || s.name.empty()) return false;    //if given empty return false

        int n = stoi(f[2]);
        if (n < 0 || f.size() != static_cast<size_t>(3 + n)) return false; //static_cast<size_t>expression 3 + n into the type size_t, which is commonly used for vector sizes.

        s.courses.clear(); // Clear the courses vector before adding new courses
        for (int i = 0; i < n; i++) {
            vector<string> c = splitString(f[3 + i], ',');
            if (c.size() != 3) return false;

            Course course;
            course.code        = c[0];
            course.creditHours = stoi(c[1]);
            course.gradePoint  = stod(c[2]);
            if (course.code.empty() ||
                course.creditHours <= 0 || course.creditHours > MAX_CREDIT ||
                course.gradePoint < 0.0 || course.gradePoint > MAX_GRADE_POINT)
                return false;
            s.courses.push_back(course); //	Store the object in the student's vector.
        }
        s.cgpa = 0.0;
    } catch (...) {          // stoi/stod failed (non-numeric text)
        return false;
    }
    return true;
}

// Programmers: <names>
// Purpose: Load all students from the data file into the vector.
//          Bad lines and duplicate matric numbers are skipped with a warning.
//          Returns false if the file cannot be opened.
// ifstream  it allows the program to read information from a file.
bool loadData(const string& filename, vector<Student>& students) { 
    ifstream inFile(filename); //"&" This means the function works directly with the original student vector instead of creating another copy.
    if (!inFile) {
        cout << "[Warning] Cannot open '" << filename
             << "'. Starting with an empty student list.\n";
        return false;
    }

    string line;
    int lineNo = 0, skipped = 0; //to keep track of the line number and the number of skipped lines
    while (getline(inFile, line)) {
        lineNo++; //Every time the program reads a new line, it increases the line number by one.
        if (!line.empty() && line.back() == '\r') line.pop_back();  // Windows files
        if (line.empty()) continue;

        Student s;
        if (!parseStudentLine(line, s)) {
            cout << "[Warning] Line " << lineNo << " is invalid and was skipped.\n";
            skipped++;
        } else if (searchByMatric(students, s.matric) != nullptr) { //nullptr represents a null pointer, meaning no valid object is being pointed to.
            cout << "[Warning] Line " << lineNo << ": duplicate matric "
                 << s.matric << " skipped.\n";
            skipped++;
        } else {
            students.push_back(s);
        }
    }
    inFile.close();

    cout << "Loaded " << students.size() << " student(s) from '" << filename << "'";
    if (skipped > 0) cout << " (" << skipped << " line(s) skipped)";
    cout << ".\n";
    return true;
}

// Programmers: <names>
// Purpose: Save all students back to the data file in the same format.
//          Returns false if the file cannot be written.
bool saveData(const string& filename, const vector<Student>& students) {
    ofstream outFile(filename); //output file stream.Allow to write data to a file.
    if (!outFile) {
        cout << "[Error] Cannot write to '" << filename << "'.\n";
        return false;
    }
    for (size_t i = 0; i < students.size(); i++) {
        const Student& s = students[i];
        outFile << s.matric << '|' << s.name << '|' << s.courses.size();
        for (size_t j = 0; j < s.courses.size(); j++) {
            outFile << '|' << s.courses[j].code << ','
                    << s.courses[j].creditHours << ','
                    << fixed << setprecision(2) << s.courses[j].gradePoint;
        }
        outFile << '\n';
    }
    outFile.close();
    cout << "Saved " << students.size() << " student(s) to '" << filename << "'.\n";
    return true;
}
