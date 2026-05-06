#ifndef PERSON_H
#define PERSON_H


#include <string>
using namespace std;

class Person{

protected:
    string name;
    string major;

public:
    Person();
    Person(string n, string m);
    virtual ~Person();


    string getName() const;
    string getMajor() const;

    void setName(string n);
    void setMajor(string m);


};



#endif // PERSON_H
