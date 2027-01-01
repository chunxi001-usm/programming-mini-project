// ============================================================================
// Project     : Student Academic Performance Management System
// File        : main.cpp
// Course      : EEE123 - Computer Programming for Engineers (Mini Project)
// Programmers : AFIQ BIN AHMAD FAIZUL (2601691), <Zara808 (25203660)>,<NUR IRFAN BIN JAINOL (26104736)>, <CHUNG CHUN XI (26103983)>
// Purpose     : Main program. Only CALLS functions, to show the full sequence:
//               welcome -> load data -> calculate CGPA -> menu loop -> save.
// ============================================================================
#include "student.h"
using namespace std;

int main() {
    vector<Student> students;
    int choice;

    displayWelcome();
    loadData(DATA_FILE, students);
    updateAllCGPA(students);

    do {
        displayMenu();
        choice = getValidInt("Enter your choice (1-8): ", 1, MENU_EXIT);
        runChoice(choice, students);
    } while (choice != MENU_EXIT);

    saveData(DATA_FILE, students);
    displayGoodbye();
    return 0;
}
