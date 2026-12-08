//
// Created by Nathan Luca on 12/7/2026.
//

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

Student::Student() { //default constructor with empty values
    fullName = "N/A";
    scores = {};
    averageScore = 0.0;
}

Student::Student(string fullName, vector<double> scores) { //constructor with user entered values
    this->fullName = fullName;
    this->scores = scores;
    CalculateAverage(); //like in directions, since provided a scores, can solve for average,
}

void Student::CalculateAverage() { //finds the average of  a student scores
    double scoresSum = 0.0;
    for (int i = 0; i < scores.size(); i++) {
        scoresSum += scores.at(i);
    }
    averageScore = static_cast<double>(scoresSum) / scores.size();
}

string Student::GetFullName() {
    return fullName;
}
vector<double> Student::Getscores() {
    return this->scores;

}
double Student::GetAverage() {
    return averageScore;
}

void Student::SetFullName(string fullName) {
    this->fullName = fullName;
}

void Student::SetScores(vector<double> scores) { //calls calculateaverage() for every new set of scores
    this->scores = scores;
    CalculateAverage();
}