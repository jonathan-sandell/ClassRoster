//
//  main.cpp
//  Class Roster
//
//  Created by Jonathan Sandell on 6/5/25.
//

#include <iostream>
#include "degree.h"
#include "student.h"
#include "roster.h"

using namespace std;

const string studentData[] = {
    "A1,John,Smith,John1989@gm ail.com,20,30,35,40,SECURITY",
    "A2,Suzan,Erickson,Erickson_1990@gmailcom,19,50,30,40,NETWORK",
    "A3,Jack,Napoli,The_lawyer99yahoo.com,19,20,40,33,SOFTWARE",
    "A4,Erin,Black,Erin.black@comcast.net,22,50,58,40,SECURITY",
    "A5,Jonathan,Sandell,jsande66@wgu.edu,35,6,6,6,SOFTWARE"
};

const int STUDENTCOUNT = 5;

int main(int argc, const char * argv[]) {
    
    cout << "Scripting and Programming - Applications - C867" << endl;
    cout << "Programming language used: C++" << endl;
    cout << "Student ID: 012531797" << endl;
    cout << "Name: Jonathan Sandell" << endl;
    cout << "\n";
    
    //Creates new class roster
    Roster* classRoster = new Roster();
    
    //Extracts data from studentData and assigns attributes to students
    for (int i = 0; i < STUDENTCOUNT; i++) {
        classRoster->parse(studentData[i]);
    }
    
    //Shows all students currently in roster
    classRoster->printAll();
    
    //Shows invalid email addresses
    classRoster->printInvalidEmails();
    
    //Shows average days in a course for all students in roster
    for (int i = 0; i < STUDENTCOUNT; i++) {
        string studentID = classRoster->GetClassRosterArray()[i]->GetStudentID();
        classRoster->printAverageDaysInCourse(studentID);
    }
    
    //Shows all students enrolled in specified degree program
    classRoster->printByDegreeProgram(SOFTWARE);
    
    //Removes student from roster by specified student ID
    classRoster->remove("A3");
    
    //Shows all students currently in roster
    classRoster->printAll();
    
    //Removes student from roster by specified student ID
    //Error will be displayed if student is not found
    classRoster->remove("A3");
    
    //Deletes class roster from memory
    delete classRoster;
    
    return 0;
}
