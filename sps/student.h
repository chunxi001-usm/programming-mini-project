// ============================================================================
// File        : student.h
// Project     : Student Academic Performance Management System
// Programmers : AFIQ BIN AHMAD FAIZUL (2601691), <Zara808 (25203660)>,<NUR IRFAN BIN JAINOL (26104736)>, <Name 4 (Matric)>
// Purpose     : Shared data structures, constants and function prototypes
//               used by all the .cpp files of the project.
// ASSUMPTIONS : - Grades use the 4.00 scale (A=4.00 ... F=0.00), see GRADE_* tables.
//               - CGPA = sum(gradePoint x creditHours) / sum(creditHours).
//               - Number of students/courses is NOT fixed: everything is read
//                 from the data file, so the system works with any data size.
//               - Matric numbers are unique; '|' and ',' are not allowed in text.
// ============================================================================
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>

// ---------------------------- Constants ------------------------------------
const std::string DATA_FILE = "students.txt";  // default data file
const int    MAX_COURSES     = 15;   // max courses per student (input limit)
const int    MAX_CREDIT      = 10;   // max credit hours per course
const double MAX_GRADE_POINT = 4.00;
const int    MENU_EXIT       = 8;

const int NUM_GRADES = 11;           // grade table (arrays)
const std::string GRADE_LETTERS[NUM_GRADES] =
    {"A","A-","B+","B","B-","C+","C","C-","D+","D","F"};
const double GRADE_POINTS[NUM_GRADES] =
    {4.00,3.67,3.33,3.00,2.67,2.33,2.00,1.67,1.33,1.00,0.00};

const int NUM_CLASSES = 4;           // performance classes
const std::string CLASS_LABELS[NUM_CLASSES] =
    {"Distinction","Good","Pass","At Risk"};

// ---------------------------- Data structures ------------------------------
struct Course {
    std::string code;        // e.g. "EEE123"
    int         creditHours; // e.g. 4
    double      gradePoint;  // e.g. 3.67
};

struct Student {
    std::string         matric;
    std::string         name;
    std::vector<Course> courses;  // any number of courses (generic)
    double              cgpa;
};

// ---------------------------- fileio.cpp -----------------------------------
std::vector<std::string> splitString(const std::string& text, char delimiter);
bool parseStudentLine(const std::string& line, Student& s);
bool loadData(const std::string& filename, std::vector<Student>& students);
bool saveData(const std::string& filename, const std::vector<Student>& students);

// ---------------------------- input.cpp ------------------------------------
int         getValidInt(const std::string& prompt, int minVal, int maxVal);
std::string getValidText(const std::string& prompt, bool allowSpaces);
double      getValidGrade(const std::string& prompt);
bool        getYesNo(const std::string& prompt);
void        addStudent(std::vector<Student>& students);
void        deleteStudent(std::vector<Student>& students);

// ---------------------------- calc.cpp -------------------------------------
double   letterToPoint(const std::string& letter, bool& ok);
double   totalQualityPoints(const std::vector<Course>& courses, std::size_t n); 
int      totalCredits(const std::vector<Course>& courses, std::size_t n);       
double   calculateCGPA(const Student& s);
void     updateAllCGPA(std::vector<Student>& students);
int      findBestStudent(const std::vector<Student>& students);
int      findWorstStudent(const std::vector<Student>& students);
double   calculateMean(const std::vector<Student>& students);
void     sortByCGPA(std::vector<Student>& students);
Student* searchByMatric(std::vector<Student>& students, const std::string& matric);
int      getClassIndex(double cgpa);
std::string getClassification(double cgpa);

// ---------------------------- display.cpp ----------------------------------
void displayWelcome();
void displayGoodbye();
void displayMenu();
void displayAllStudents(const std::vector<Student>& students);
void displayStudentDetails(const Student& s);
void displayStudentsWithCGPA(const std::vector<Student>& students, double cgpa);
void displayBestWorst(const std::vector<Student>& students);
void displaySummary(const std::vector<Student>& students);

// ---------------------------- menu.cpp -------------------------------------
void searchAndShowStudent(std::vector<Student>& students);
void runChoice(int choice, std::vector<Student>& students);

#endif
