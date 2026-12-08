/* Author: Nathan Luca
Date: 12/1/2026
   Project Name: Classes & Objects
*/

#include "Student.h"

#include <iostream>  // For std::cin, std::cout, std::endl
#include <string>    // For std::string
#include <vector>    // For std::vector
#include <iomanip>   // For I/O manipulators
#include <limits>    // For std::numeric_limits
#include <cctype>    // For toupper, tolower
#include <cstring>   // For C-string functions
#include <cmath>     // For math functions like pow
#include <algorithm> // For std::sort, etc.
#include <fstream>   // For file I/O
#include <sstream>   // For string streams
using namespace std;

// Function to display menu and get user choice
int getMenuChoice();
// CRUD operation functions (pass studentRoster by reference)
void loadRoster(std::vector<Student>& roster, const std::string& filename);
void addStudent(std::vector<Student>& roster);
void viewStudents(const std::vector<Student>& roster);
void updateStudent(std::vector<Student>& roster);
void deleteStudent(std::vector<Student>& roster);
void saveRoster(const std::vector<Student>& roster, const std::string& filename);

int main() {
    vector<Student> studentRoster;
    int choice;

    loadRoster(studentRoster, "student.txt");
    do {
        choice = getMenuChoice();
        switch (choice) {
            case 1:
                addStudent(studentRoster);
                break;
            case 2:
                viewStudents(studentRoster);
                break;
            case 3:
                updateStudent(studentRoster);
                break;
            case 4:
                deleteStudent(studentRoster);
                break;
            case 5:
                saveRoster(studentRoster, "students.txt");
                break;
            case 6:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }

    } while (choice !=6);

    return 0; // Indicates that the program finished successfully
}

int getMenuChoice() {
    int userChoice;

    cout << endl;
    cout << "1. Add Student\n";
    cout << "2. View Students\n";
    cout << "3. Update Student\n";
    cout << "4. Delete Student\n";
    cout << "5. Save Student\n";
    cout << "6. Exit\n";

    cin >> userChoice;
    while (!(userChoice >=1 && userChoice <=6)) { //Valid options between 0 and 7 exclusive
        cin.ignore(); //clears buffer
        cout << "Not a valid integer. Try again: " << endl;
        cin >> userChoice;
    }
    return userChoice;
}

void loadRoster(std::vector<Student>& roster, const std::string& filename) {
    Student currStudent;
    ifstream dataFS;
    string currentLine;
    string firstName;
    string lastName;
    string fullName;
    int score1;
    int score2;
    int score3;
    vector<double> currStudentScores;
    istringstream currentLineStream;

    dataFS.open(filename);
    if (!dataFS.is_open()) { //checks if file is opened
        cout << "Unable to open file " << filename << endl;
        exit(-1);
    }

    getline(dataFS, currentLine);
    while (!dataFS.fail()) {
        currentLineStream.str(currentLine);
        currentLineStream >> firstName >> lastName >> score1 >> score2 >> score3; //collect student firstname, lastname, and three scores
        fullName = firstName + " " + lastName; //form fullName

        currStudent.SetFullName(fullName); //save fullname
        currStudentScores.push_back(score1);
        currStudentScores.push_back(score2);
        currStudentScores.push_back(score3);
        currStudent.SetScores(currStudentScores); //save student scores
        roster.push_back(currStudent); //save student object with saved scores to roster

        //clear, reset, restart
        currStudentScores.clear();
        currentLineStream.clear();
        getline(dataFS, currentLine);
    }

    dataFS.close(); //close file
    cout << "Roster loaded" << endl;
}

void saveRoster(const std::vector<Student> &roster, const std::string &filename) {
    ofstream dataFS;
    Student currStudent;
    vector<double> currStudentScores;

    dataFS.open(filename);
    if (!dataFS.is_open()) { //check is file is opened
        cout << "Unable to open file " << filename << endl;
        exit(-1);
    }
    // Send name and the scores for each student object to output file
   for (int i = 0; i < roster.size(); i++) {
       currStudent = roster[i];
       dataFS << currStudent.GetFullName() << " ";
       currStudentScores = currStudent.Getscores();
       for (int j = 0; j < currStudentScores.size(); j++) {
           dataFS << currStudentScores[j] << " ";
       }
       dataFS << endl;
    }
    dataFS.close();
    cout << "Roster saved" << endl;
}

void addStudent(std::vector<Student>& roster) {
    Student currStudent;
    string fullName;
    string firstName;
    string lastName;
    int score1;
    int score2;
    int score3;
    vector<double> studentScores;

    cout << "Enter student's first name, last name, and three scores on one line with spaces: " << endl;
    cin >> firstName >> lastName >> score1 >> score2 >> score3; //get input from user
    fullName = firstName + " " + lastName + ","; //form fullname

    //save scores to a vector
    studentScores.push_back(score1);
    studentScores.push_back(score2);
    studentScores.push_back(score3);

    currStudent.SetFullName(fullName); //sent student name
    currStudent.SetScores(studentScores);//save scores for the student
    roster.push_back(currStudent);//add student to roster
    cout << "Student added" << endl;
    }

void viewStudents(const std::vector<Student>& roster) {
    Student currStudent;
    if (roster.size() != 0) { //Check if roster is empty
        //Prints the student name for each student object in roster
        cout << "Students in roster:" << endl;
        for (int i = 0; i < roster.size(); i++) {
            currStudent = roster[i];
           cout << currStudent.GetFullName() << endl;
        }
    }
    else {
        cout << "Roster Empty" << endl;
    }
    cout << endl;
}

void updateStudent(std::vector<Student>& roster) {
    Student currStudent;
    string fullName;
    string firstName;
    string lastName;
    int score1;
    int score2;
    int score3;
    vector<double> studentScores;

    cout << "Enter student's full name (first and last): " << endl;
    cin >> firstName >> lastName; //Get input from user
    fullName = firstName + " " + lastName;
    cout << "Student to find is: " << fullName << endl;
    fullName = fullName + ",";
    bool studFound = false;

    for (int i = 0; i < roster.size(); i++) {
        currStudent = roster.at(i);
        if (currStudent.GetFullName() == fullName) {
            cout << "Enter new scores seperated by a space (3 scores):" << endl;
            cin >> score1 >> score2 >> score3;
            //Save the new scores to a vector
            studentScores.push_back(score1);
            studentScores.push_back(score2);
            studentScores.push_back(score3);

            //Set the student object with the new scores
            currStudent.SetScores(studentScores);
            studFound = true; //Set studFound to true when student is found
        }
    }
    if (!studFound) {
        cout << "Student not found" << endl;
    }
    cout << "Student updated" << endl;
}

void deleteStudent(std::vector<Student>& roster) {
    Student currStudent;
    string fullName;
    string firstName;
    string lastName;
    char deleteChar;

    cout << "Enter student's full name (first and last): " << endl;
    cin >> firstName >> lastName; //get input from the user
    fullName = firstName + " " + lastName + ",";

    for (int i = 0; i < roster.size(); i++) { //look in teh roster for the student to be deleted
        if (roster[i].GetFullName() == fullName) {
            cout << "Student " << fullName << "found." << "Are you sure you want to delete? (y for yes, n for no):" << endl; //confirm that the student is to be deleted
            cin >> deleteChar;
            if (deleteChar == 'y') { //deleteChar used for user control
                roster.erase(roster.begin() + i); //Erase the student wanted to be deleted
                cout << "Student " << fullName << " deleted." << endl;
            }
            else {
                cout << "Student " << fullName << " not deleted." << endl;
            }
            break; //leave loop after student is found
        }
        else {
            cout << "Student not found" << endl;
        }
    }
}



