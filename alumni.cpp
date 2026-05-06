#include "alumni.h"


Alumni::Alumni() : Person() {
    company = "";
    jobTitle = "";
    description = "";
    alumniSchool = "";

}


Alumni::Alumni(string n, string m, string c, string j, string d, string s) : Person(n,m) {
    company = c;
    jobTitle = j;
    description = d;
    alumniSchool = s;
}


string Alumni::getCompany() const{
    return company;
}


string Alumni::getJobTitle() const{
    return jobTitle;
}


string Alumni::getDescription() const{
    return description;
}


string Alumni::getAlumniSchool() const{
    return alumniSchool;
}

void Alumni::setCompany(string c) {
    company = c;
}


void Alumni::setJobTitle(string j) {
    jobTitle = j;
}


void Alumni::setDescription(string d){
    description = d;
}


void Alumni::setAlumniSchool(string s) {
    alumniSchool = s;
}