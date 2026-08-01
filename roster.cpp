//
//  roster.cpp
//  Class Roster
//
//  Created by Jonathan Sandell on 6/5/25.
//
#include "roster.h"
#include "student.h"
#include <sstream>

Roster::Roster(){}
Roster::~Roster() {
    for (int i = 0; i < classRosterArray.size(); i++) {
        classRosterArray[i] = nullptr;
        delete[] classRosterArray[i];
    }
    cout << "Destructor called for Class Roster" << endl;
}
    
//Parses through student data to assign attributes for each student, and passes values to "add" function
void Roster::parse(const string studentData) {
    vector<string> parsedLine;
    string token;
    DegreeProgram degreeProgram;
    stringstream ss(studentData);
    while (getline(ss, token, ',')) {
        parsedLine.push_back(token);
    }
    
    string studentID = parsedLine[0];
    string firstName = parsedLine[1];
    string lastName = parsedLine[2];
    string emailAddress = parsedLine[3];
    int age = stoi(parsedLine[4]);
    int daysInCourse1 = stoi(parsedLine[5]);
    int daysInCourse2 = stoi(parsedLine[6]);
    int daysInCourse3 = stoi(parsedLine[7]);
    
    if (parsedLine[8] == "SECURITY") {
            degreeProgram = SECURITY;
    }
    else if (parsedLine[8] == "NETWORK") {
            degreeProgram = NETWORK;
    }
    else if (parsedLine[8] == "SOFTWARE") {
            degreeProgram = SOFTWARE;
    }
        
    add(studentID, firstName, lastName, emailAddress, age, daysInCourse1, daysInCourse2, daysInCourse3, degreeProgram);
    
}
//Creates new Student objects to populate roster
void Roster::add(string studentID, string firstName, string lastName, string emailAddress, int age, int daysInCourse1, int daysInCourse2, int daysInCourse3, DegreeProgram degreeProgram) {
    
    int daysInCourse[] = {daysInCourse1, daysInCourse2, daysInCourse3};
    Student* student = new Student(studentID, firstName, lastName, emailAddress, age, daysInCourse, degreeProgram);
    classRosterArray.push_back(student);
    
}
//Removes student from roster by student ID
void Roster::remove(string studentID) {
    size_t arraySize = classRosterArray.size();
    for (int i = 0; i < arraySize; i++) {
        if (classRosterArray[i]->GetStudentID() == studentID) {
            classRosterArray.erase(classRosterArray.begin() + i);
            break;
        }
        if (i == (arraySize - 1)) {
            cout << "Student with ID: " << studentID << " not found" << endl;
            cout << "\n";
        }
    }
}
//Prints all students in classRosterArray
void Roster::printAll() {
    size_t size = classRosterArray.size();
    cout << "Displaying all current students in roster:" << endl;
    cout << "\n";
    for (int i = 0; i < size; i++) {
        classRosterArray[i]->print();
    }
}
//Prints average number of days in the 3 courses for specified student
void Roster::printAverageDaysInCourse(string studentID) {
    size_t arraySize = classRosterArray.size();
    const int numCourses = 3;
    int sum = 0;
    for (int i = 0; i < arraySize; i++) {
        if (classRosterArray[i]->GetStudentID() == studentID) {
            for (int j = 0; j < numCourses; j++) {
                sum += classRosterArray[i]->GetNumDays()[j];
            }
            int average = sum / numCourses;
            cout << "Average days in course for student " << studentID << ": " << average << endl;
            cout << "\n";
            break;
        }
    }
}
//Verifies student email addresses and prints all invalid email addresses
void Roster::printInvalidEmails() {
    size_t arraySize = classRosterArray.size();
    cout << "Invalid emails found:" << endl;
    cout << "\n";
    for (int i = 0; i < arraySize; i++) {
        string email = classRosterArray[i]->GetEmail();
        size_t atSign = email.find('@');
        size_t dot = email.find('.');
        size_t space = email.find(' ');
        if ((atSign == string::npos) || (dot == string::npos) || (space != string::npos)) {
            cout << email << endl;
            
        }
    }
    cout << "\n";
}
//Prints student info for a specified degree program
void Roster::printByDegreeProgram(DegreeProgram degreeProgram) {
    size_t arraySize = classRosterArray.size();
    if (degreeProgram == SECURITY) {
        cout << "Students enrolled in Security program: " << endl;
        cout << "\n";
    }
    if (degreeProgram == NETWORK) {
        cout << "Students enrolled in Network program: " << endl;
        cout << "\n";
    }
    if (degreeProgram == SOFTWARE) {
        cout << "Students enrolled in Software program: " << endl;
        cout << "\n";
    }
    for (int i = 0; i < arraySize; i++) {
        if (classRosterArray[i]->GetDegreeProgram() == degreeProgram) {
            
            classRosterArray[i]->print();
        }
    }
    cout << "\n";
}
//Allows access to classRosterArray
vector<Student*> Roster::GetClassRosterArray() {
    return classRosterArray;
}
