#include "student.h"

Student::Student(){
    interest = "";
    careerGoal = "";
    targetTransferCollege = "";
}


Student::Student(string n, string m, string i, string g, string ttc) : Person(n,m) {
    interest = i;
    careerGoal = g;
    targetTransferCollege = ttc;

}


string Student::getInterest() {
    return interest;
}


string Student::getCareerGoal() {
    return careerGoal;
}


string Student::getTargetTransferCollege() {
    return targetTransferCollege;

}


void Student::setInterest(string i) {
    interest = i;
}


void Student::setCareerGoal(string g) {
    careerGoal = g;
}


void Student::setTargetTransferCollege(string ttc) {
    targetTransferCollege = ttc;
}