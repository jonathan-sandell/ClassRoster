//
//  student.h
//  Class Roster
//
//  Created by Jonathan Sandell on 6/5/25.
//
#ifndef STUDENTH
#define STUDENTH

#include <iostream>
#include "degree.h"
#include <string>
#include <algorithm>
using namespace std;

const int SIZE = 3;

class Student {
public:
    Student();
    Student(string userID, string userFirst, string userLast, string userEmail, int userAge, int userNumDays[SIZE], DegreeProgram userDegree);
    string GetStudentID() const;
    string GetFirstName() const;
    string GetLastName() const;
    string GetEmail() const;
    int GetAge() const;
    int* GetNumDays();
    DegreeProgram GetDegreeProgram() const;
    
    void SetStudentID(string studentID);
    void SetFirstName(string firstName);
    void SetLastName(string lastName);
    void SetEmail(string emailAddress);
    void SetAge(int age);
    void SetNumDays(int daysInCourse[SIZE]);
    void SetDegreeProgram(DegreeProgram degreeProgram);
    
    void print();
                        
private:
    string studentID;
    string firstName;
    string lastName;
    string emailAddress;
    int age;
    int daysInCourse[SIZE];
    DegreeProgram degreeProgram;
};
    
#endif
