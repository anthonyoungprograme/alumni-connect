#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include "person.h"

using namespace std;

class Student : public Person {
private:
    string interest;
    string careerGoal;
    string targetTransferCollege;

public:
    Student();
    Student(string n, string m, string i, string g, string ttc);

    string getInterest();
    string getCareerGoal() ;
    string getTargetTransferCollege();

    void setInterest(string i);
    void setCareerGoal(string g);
    void setTargetTransferCollege(string ttc);

};


#endif // STUDENT_H
