//
//  roster.h
//  Class Roster
//
//  Created by Jonathan Sandell on 6/5/25.
//
#ifndef ROSTERH
#define ROSTERH

#include <vector>
#include "degree.h"
#include "student.h"
using namespace std;

class Roster : public Student {
public:
    Roster();
    
    ~Roster();
    
    using Student::Student;
    
    void parse(const string studentData);
    
    void add(string studentID, string firstName, string lastName, string emailAddress, int age, int daysInCourse1, int daysInCourse2, int daysInCourse3, DegreeProgram degreeProgram);
    
    void remove(string studentID);
    
    void printAll();
    
    void printAverageDaysInCourse(string studentID);
    
    void printInvalidEmails();
    
    void printByDegreeProgram(DegreeProgram degreeProgram);
    
    vector<Student*> GetClassRosterArray();
    
   
private:
    vector<Student*> classRosterArray;
};

#endif
