//
// Created by Nathan Luca on 12/7/2026.
//

#ifndef STUDENT_ROSTER_MANAGER_STUDENT_H
#define STUDENT_ROSTER_MANAGER_STUDENT_H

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

class Student {
public:
    Student();
    Student(string name, vector<double> scores);
    string GetFullName();
    vector<double> Getscores();
    double GetAverage();
    void SetFullName(string fullName);
    void SetScores(vector<double> scores);
    ostream& operator<<(ostream& is) {// Read data from 'is' into 'obj'
        is << "[" << this->GetFullName() << "]" << "-Avg: " << fixed << setprecision(2) << averageScore << endl;
        return is;

    }
    bool operator==(Student rhs) { //== comparison between two names of the class
        if (this->GetFullName() == rhs.GetFullName()) {
            return true;
        }
        else {
            return false;
        }
    }
private:
    string fullName;
    vector<double> scores;
    double averageScore;
    void CalculateAverage(); //below class, inc
};


#endif //STUDENT_ROSTER_MANAGER_STUDENT_H
