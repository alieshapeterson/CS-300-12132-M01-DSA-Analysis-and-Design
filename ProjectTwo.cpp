#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

// ==============================
// Course Structure
// ==============================
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// ==============================
// Global Data Structure (Hash Table)
// ==============================
unordered_map<string, Course> courseTable;

// ==============================
// Helper: Convert to uppercase
// ==============================
string toUpper(string str) {
    transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

// ==============================
// Load Data from courses.txt
// ==============================
void loadData() {

    string filename = "courses.txt";
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open courses.txt file." << endl;
        return;
    }

    vector<string> rawLines;
    unordered_map<string, bool> courseNumbers;
    string line;

    // FIRST PASS: read + collect course numbers
    while (getline(file, line)) {

        if (line.empty()) continue;

        rawLines.push_back(line);

        stringstream ss(line);
        string token;

        getline(ss, token, ',');

        if (token.empty()) {
            cout << "Error: Invalid course number." << endl;
            return;
        }

        courseNumbers[token] = true;
    }

    file.close();

    // SECOND PASS: build course objects
    for (string line : rawLines) {

        stringstream ss(line);
        string token;
        vector<string> tokens;

        while (getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 2) {
            cout << "Error: Invalid file format." << endl;
            return;
        }

        Course course;
        course.courseNumber = tokens[0];
        course.courseTitle = tokens[1];

        for (int i = 2; i < tokens.size(); i++) {

            string prereq = tokens[i];

            if (courseNumbers.find(prereq) == courseNumbers.end()) {
                cout << "Error: Prerequisite not found: " << prereq << endl;
                return;
            }

            course.prerequisites.push_back(prereq);
        }

        courseTable[course.courseNumber] = course;
    }

    cout << "Courses loaded successfully." << endl;
}

// ==============================
// Print sorted course list
// ==============================
void printCourseList() {

    if (courseTable.empty()) {
        cout << "Please load data first." << endl;
        return;
    }

    vector<Course> courses;

    for (auto& pair : courseTable) {
        courses.push_back(pair.second);
    }

    sort(courses.begin(), courses.end(),
        [](Course a, Course b) {
            return a.courseNumber < b.courseNumber;
        });

    cout << "\nHere is a sample schedule:\n";

    for (Course c : courses) {
        cout << c.courseNumber << ", " << c.courseTitle << endl;
    }
}

// ==============================
// Print single course details
// ==============================
void printCourse(string courseNumber) {

    if (courseTable.empty()) {
        cout << "Please load data first." << endl;
        return;
    }

    courseNumber = toUpper(courseNumber);

    if (courseTable.find(courseNumber) == courseTable.end()) {
        cout << "Course not found." << endl;
        return;
    }

    Course c = courseTable[courseNumber];

    cout << c.courseNumber << ", " << c.courseTitle << endl;

    if (c.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    }
    else {
        cout << "Prerequisites:" << endl;

        for (string prereq : c.prerequisites) {

            if (courseTable.find(prereq) != courseTable.end()) {
                Course p = courseTable[prereq];
                cout << p.courseNumber << ", " << p.courseTitle << endl;
            }
            else {
                cout << prereq << " (missing data)" << endl;
            }
        }
    }
}

// ==============================
// MAIN MENU
// ==============================
int main() {

    int choice = 0;
    string courseNumber;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {

        cout << "\n1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;
        cout << "What would you like to do? ";

        cin >> choice;

        switch (choice) {

        case 1:
            // AUTO LOAD FILE
            loadData();
            break;

        case 2:
            printCourseList();
            break;

        case 3:
            cout << "What course do you want to know about? ";
            cin >> courseNumber;
            printCourse(courseNumber);
            break;

        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}