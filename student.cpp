//
//  student.cpp
//  Class Roster
//
//  Created by Jonathan Sandell on 6/5/25.
//
#include "student.h"
Student::Student(){}
Student::Student(string userID, string userFirst, string userLast, string userEmail, int userAge, int userNumDays[SIZE], DegreeProgram userDegree) {
    studentID = userID;
    firstName = userFirst;
    lastName = userLast;
    emailAddress = userEmail;
    age = userAge;
    for (int i = 0; i < SIZE; i++) {
        daysInCourse[i] = userNumDays[i];
    }
    degreeProgram = userDegree;
}

//Getter functions
string Student::GetStudentID() const {
    return studentID;
}

string Student::GetFirstName() const {
    return firstName;
}

string Student::GetLastName() const {
    return lastName;
}

string Student::GetEmail() const {
    return emailAddress;
}

int Student::GetAge() const {
    return age;
}

int* Student::GetNumDays() {
    return daysInCourse;
}

DegreeProgram Student::GetDegreeProgram() const {
    return degreeProgram;
}

//Setter functions
void Student::SetStudentID(string studentID) {
    studentID = studentID;
}

void Student::SetFirstName(string firstName) {
    firstName = firstName;
}

void Student::SetLastName(string lastName) {
    lastName = lastName;
}

void Student::SetEmail(string emailAddress) {
    emailAddress = emailAddress;
}

void Student::SetAge(int age) {
    age = age;
}

void Student::SetNumDays(int daysInCourse[]) {
   for (int i = 0; i < SIZE; i++) {
       daysInCourse[i] = daysInCourse[i];
    }
}

void Student::SetDegreeProgram(DegreeProgram userDegree) {
    degreeProgram = userDegree;
}

//Print function
void Student::print() {
    cout << studentID << "    " << "First Name: " << firstName << "    " << "Last Name: " << lastName << "    " << "Email: " << emailAddress << "    " << "Age: " << age << "    " << "daysInCourse: {";
    for (int i = 0; i < SIZE; i++) {
        cout << daysInCourse[i];
        if (i != (SIZE - 1)) {
            cout << ", ";
        }
    }
    switch (degreeProgram) {
        case 0:
            cout << "} Degree Program: Security" << endl;
            cout << "\n";
            break;
        case 1:
            cout << "} Degree Program: Network" << endl;
            cout << "\n";
            break;
        case 2:
            cout << "} Degree Program: Software" << endl;
            cout << "\n";
            break;
    }
}
