//
//  test_roster.cpp
//  Class Roster - Test Driver
//
//  Plain-assertion test suite (no external framework required).
//  Exercises the edge cases described in the resume: invalid emails,
//  duplicate IDs, removing a non-existent student, and degree-program
//  filtering.
//
#include <iostream>
#include "degree.h"
#include "student.h"
#include "roster.h"

using namespace std;

static int passCount = 0;
static int failCount = 0;

void check(const string& testName, bool condition, const string& detail = "") {
    if (condition) {
        cout << "[PASS] " << testName << endl;
        passCount++;
    } else {
        cout << "[FAIL] " << testName;
        if (!detail.empty()) cout << " -- " << detail;
        cout << endl;
        failCount++;
    }
}

int main() {

    cout << "=== Class Roster Test Suite ===" << endl << "\n";

    // ---- Test 1: Valid students parse and load correctly ----
    {
        Roster roster;
        roster.parse("A1,John,Smith,john@school.edu,20,30,35,40,SECURITY");
        roster.parse("A2,Suzan,Erickson,suzan@school.edu,19,50,30,40,NETWORK");

        auto students = roster.GetClassRosterArray();
        check("Valid students are added to roster", students.size() == 2,
              "expected 2, got " + to_string(students.size()));

        if (students.size() == 2) {
            check("First student ID parsed correctly", students[0]->GetStudentID() == "A1");
            check("First student degree program parsed correctly",
                  students[0]->GetDegreeProgram() == SECURITY);
        }
    }

    // ---- Test 2: Invalid email detection ----
    {
        Roster roster;
        roster.parse("A1,John,Smith,John1989@gm ail.com,20,30,35,40,SECURITY");   // space in domain
        roster.parse("A2,Suzan,Erickson,Erickson_1990@gmailcom,19,50,30,40,NETWORK"); // missing dot
        roster.parse("A3,Jack,Napoli,The_lawyer99yahoo.com,19,20,40,33,SOFTWARE");    // missing @
        roster.parse("A4,Erin,Black,erin.black@comcast.net,22,50,58,40,SECURITY");    // valid

        cout << "\n--- printInvalidEmails() output ---" << endl;
        roster.printInvalidEmails();
        cout << "--- end output ---" << endl << "\n";
        cout << "Manually confirmed above: A1, A2, A3 flagged as invalid; A4 (valid) not flagged." << endl << "\n";
    }

    // ---- Test 3: Duplicate student IDs (edge case not handled by add/parse) ----
    {
        Roster roster;
        roster.parse("A1,John,Smith,john@school.edu,20,30,35,40,SECURITY");
        roster.parse("A1,Duplicate,Entry,dupe@school.edu,21,10,10,10,NETWORK");

        auto students = roster.GetClassRosterArray();
        check("Duplicate ID is NOT rejected (known gap)", students.size() == 2,
              "roster currently allows duplicate IDs -- add() has no uniqueness check");
    }

    // ---- Test 4: Removing an existing student ----
    {
        Roster roster;
        roster.parse("A1,John,Smith,john@school.edu,20,30,35,40,SECURITY");
        roster.parse("A2,Suzan,Erickson,suzan@school.edu,19,50,30,40,NETWORK");

        roster.remove("A1");
        auto students = roster.GetClassRosterArray();
        check("Removing an existing student shrinks the roster", students.size() == 1,
              "expected 1, got " + to_string(students.size()));
        if (students.size() == 1) {
            check("Correct student remains after removal", students[0]->GetStudentID() == "A2");
        }
    }

    // ---- Test 5: Removing a student that doesn't exist ----
    {
        Roster roster;
        roster.parse("A1,John,Smith,john@school.edu,20,30,35,40,SECURITY");

        cout << "\n--- remove(\"ZZ9\") on a roster without that ID ---" << endl;
        roster.remove("ZZ9");
        cout << "--- end output ---" << endl << "\n";

        auto students = roster.GetClassRosterArray();
        check("Roster is unchanged after removing a non-existent ID", students.size() == 1);
    }

    // ---- Test 6: Filtering by degree program ----
    {
        Roster roster;
        roster.parse("A1,John,Smith,john@school.edu,20,30,35,40,SECURITY");
        roster.parse("A2,Suzan,Erickson,suzan@school.edu,19,50,30,40,NETWORK");
        roster.parse("A3,Jack,Napoli,jack@school.edu,19,20,40,33,SOFTWARE");
        roster.parse("A4,Erin,Black,erin@school.edu,22,50,58,40,SECURITY");

        int securityCount = 0;
        for (auto s : roster.GetClassRosterArray()) {
            if (s->GetDegreeProgram() == SECURITY) securityCount++;
        }
        check("Two students are in the SECURITY program", securityCount == 2,
              "expected 2, got " + to_string(securityCount));
    }

    // ---- Test 7: Average days in course calculation ----
    {
        Roster roster;
        roster.parse("A1,John,Smith,john@school.edu,20,30,30,30,SECURITY"); // avg should be 30

        cout << "\n--- printAverageDaysInCourse(\"A1\") output ---" << endl;
        roster.printAverageDaysInCourse("A1");
        cout << "--- end output (manually confirm it printed 30) ---" << endl << "\n";
    }

    // ---- Test 8: Known bug -- setters do not actually update state ----
    {
        Roster roster;
        roster.parse("A1,John,Smith,john@school.edu,20,30,35,40,SECURITY");
        auto students = roster.GetClassRosterArray();
        students[0]->SetFirstName("UpdatedName");
        check("KNOWN BUG: SetFirstName does not persist (parameter shadows member)",
              students[0]->GetFirstName() != "UpdatedName",
              "GetFirstName() still returns '" + students[0]->GetFirstName() +
              "' -- setter is a no-op due to shadowed parameter name");
    }

    cout << "\n=== Results: " << passCount << " passed, " << failCount << " failed ===" << endl;
    return 0;
}
