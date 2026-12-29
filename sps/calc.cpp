// ============================================================================
// File        : calc.cpp
// Programmers : AFIQ BIN AHMAD FAIZUL (2601691), <Zara808 (25203660)>,<NUR IRFAN BIN JAINOL (26104736)>, <Name 4 (Matric)>
// Purpose     : All calculations: CGPA, best/worst student, mean, sorting, search.
// ============================================================================
#include "student.h"
#include <cctype>
#include <cmath>
using namespace std;

// Programmers: <names>
// Purpose: Convert a grade letter (e.g. "A-") to its grade point using the
//          grade tables. 'ok' is set to false if the letter is not valid.
double letterToPoint(const string& letter, bool& ok) {
    string up = letter;
    for (size_t i = 0; i < up.size(); i++)
        up[i] = static_cast<char>(toupper(static_cast<unsigned char>(up[i])));

    for (int i = 0; i < NUM_GRADES; i++) {
        if (up == GRADE_LETTERS[i]) {
            ok = true;
            return GRADE_POINTS[i];
        }
    }
    ok = false;
    return 0.0;
}

// Programmers: <names>
// Purpose: RECURSIVE function - sum of (gradePoint x creditHours) of the
//          first n courses.
double totalQualityPoints(const vector<Course>& courses, size_t n) {
    if (n == 0) return 0.0;                               // base case
    return courses[n - 1].gradePoint * courses[n - 1].creditHours
           + totalQualityPoints(courses, n - 1);          // recursive case
}

// Programmers: <names>
// Purpose: RECURSIVE function - sum of credit hours of the first n courses.
int totalCredits(const vector<Course>& courses, size_t n) {
    if (n == 0) return 0;
    return courses[n - 1].creditHours + totalCredits(courses, n - 1);
}

// Programmers: <NUR IRFAN BIN JAINOL (26104736)>
// Purpose: Calculate the CGPA of one student (0.0 if the student has no courses).
double calculateCGPA(const Student& s) {
    int credits = totalCredits(s.courses, s.courses.size());
    if (credits == 0) return 0.0;                         // avoid divide by zero
    return totalQualityPoints(s.courses, s.courses.size()) / credits;
}

// Programmers: <NUR IRFAN BIN JAINOL (26104736)>
// Purpose: Recalculate and store the CGPA of every student.
void updateAllCGPA(vector<Student>& students) {
    for (size_t i = 0; i < students.size(); i++)
        students[i].cgpa = calculateCGPA(students[i]);
}

// Programmers: AFIQ BIN AHMAD FAIZUL (26101691)
// Purpose: Return the index of the student with the highest CGPA (-1 if empty).
int findBestStudent(const vector<Student>& students) {
    if (students.empty()) return -1;
    int best = 0;
    for (size_t i = 1; i < students.size(); i++)
        if (students[i].cgpa > students[best].cgpa) 
        best = static_cast<int>(i);
    return best;//after the loop finishes the variable best will hold the index of the student with the highest CGPA, which is then returned. to displaybestworst void function will use this index to access the student in the vector and display their details.
}

// Programmers: AFIQ BIN AHMAD FAIZUL (26101691)
// Purpose: Return the index of the student with the lowest CGPA (-1 if empty).
int findWorstStudent(const vector<Student>& students) {
    if (students.empty()) return -1;
    int worst = 0;
    for (size_t i = 1; i < students.size(); i++)
        if (students[i].cgpa < students[worst].cgpa) worst = static_cast<int>(i);//same as findBestStudent but for worst student using < instead of > for comparison
    return worst;
}

// Programmers: <names>
// Purpose: Calculate the mean (average) CGPA of all students (0.0 if empty). passes to displaysumary function
double calculateMean(const vector<Student>& students) {
    if (students.empty())
    {
        return 0.0;
    }
    double sum = 0.0;
    for (size_t i = 0; i < students.size(); i++) 
    {
        sum += students[i].cgpa;
    }
    return sum / students.size();
}

// Programmers: <NUR IRFAN BIN JAINOL (26104736)>
// Purpose: Sort students by CGPA from highest to lowest (bubble sort).
void sortByCGPA(vector<Student>& students) {
    for (size_t pass = 0; pass + 1 < students.size(); pass++) {
        for (size_t j = 0; j + 1 < students.size() - pass; j++) {
            if (students[j].cgpa < students[j + 1].cgpa) {
                Student temp     = students[j];
                students[j]      = students[j + 1];
                students[j + 1]  = temp;
            }
        }
    }
}

// Programmers: <NUR IRFAN BIN JAINOL (26104736)>
// Purpose: Search by matric number. Returns a POINTER to the student,
//          or nullptr if not found.
Student* searchByMatric(vector<Student>& students, const string& matric) {
    for (size_t i = 0; i < students.size(); i++)
        if (students[i].matric == matric) return &students[i];
    return nullptr;
}

// Programmers: <NUR IRFAN BIN JAINOL (26104736)>
// Purpose: Map a CGPA to a performance class index (0..3).
// >=3.67 Distinction, >=3.00 Good, >=2.00 Pass, otherwise At Risk.
int getClassIndex(double cgpa) {
    if (cgpa >= 3.67) return 0;
    if (cgpa >= 3.00) return 1;
    if (cgpa >= 2.00) return 2;
    return 3;
}

// Programmers: <names>
// Purpose: Return the performance class name for a CGPA.
string getClassification(double cgpa) {
    return CLASS_LABELS[getClassIndex(cgpa)];
}
