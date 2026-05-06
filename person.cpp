#include "person.h"



Person::Person() {
    name = "";
    major = "";
}

Person::Person(string n, string m) {
    name = n;
    major = m;
}

Person::~Person() {

}


string Person::getName() const{
    return name;
}


string Person::getMajor() const{
    return major;
}

void Person::setName(string n) {
    name = n;
}

void Person::setMajor(string m) {
    major = m;
}

