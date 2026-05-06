#ifndef ALUMNI_H
#define ALUMNI_H

#include <string>
#include "person.h"
using namespace std;

class Alumni : public Person
{
private:
    string company;
    string jobTitle;
    string description;
    string alumniSchool;

public:
    Alumni();
    Alumni(string n, string m, string c, string j, string d, string s);


    string getCompany() const;
    string getJobTitle() const;
    string getDescription() const;
    string getAlumniSchool() const;

    void setCompany(string c);
    void setJobTitle(string j);
    void setDescription(string d);
    void setAlumniSchool(string s);
};

#endif // ALUMNI_H
