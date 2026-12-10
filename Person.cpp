#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

// Abstract base class for Customer and Technician
class Person {
protected:
    int id;
    string name;
    string phone;

public:
    Person() {
        id = 0;
        name = "";
        phone = "";
    }

    Person(int i, string n, string p) {
        if (i <= 0)
            throw invalid_argument("ID must be a positive number");
        if (n.empty())
            throw invalid_argument("Name is required");
        if (!isValidPhone(p))
            throw invalid_argument("Phone must be 7 to 15 digits");
        id = i;
        name = n;
        phone = p;
    }

    virtual ~Person() {}

    virtual void display() const = 0;      // pure virtual -> Person is abstract

    int getId() const { return id; }
    string getName() const { return name; }
    string getPhone() const { return phone; }

    static bool isValidPhone(const string& p) {
        if (p.size() < 7 || p.size() > 15) return false;
        for (char c : p)
            if (c < '0' || c > '9') return false;
        return true;
    }
};

#endif