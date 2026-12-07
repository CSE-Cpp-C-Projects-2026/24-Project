#include <iostream>
#include <fstream>
#include <string>
using namespace std;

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
        id = i;
        name = n;
        phone = p;
    }

    virtual ~Person() {}

    int getId() const {
        return id;
    }

    // pure virtual: every child class MUST write its own display()
    virtual void display() const = 0;
};

class Technician : public Person {
private:
    string skills;
    bool available;
    int workload;      

public:
    // Default constructor
    Technician() : Person() {
        skills = "";
        available = true;
        workload = 0;
    }

    // Parameterized constructor (first three values go to Person)
    Technician(int i, string n, string p, string s) : Person(i, n, p) {
        skills = s;
        available = true;
        workload = 0;
    }

    bool isAvailable() const {
        return available;
    }

    void setAvailable(bool status) {
        available = status;
    }

    // Give a new job to this technician
    void addJob() {
        workload = workload + 1;
    }

    // Own version of display() (overrides the Person one)
    void display() const override {
        cout << "Technician ID : " << id << endl;
        cout << "Name          : " << name << endl;
        cout << "Phone         : " << phone << endl;
        cout << "Skills        : " << skills << endl;
        cout << "Available     : " << (available ? "Yes" : "No") << endl;
        cout << "Workload      : " << workload << endl;
    }

    // Save at the end of a text file (one technician per line, separated by |)
    void save() const {
        ofstream file("technicians.txt", ios::app);
        file << id << "|" << name << "|" << phone << "|" << skills << "|"
             << available << "|" << workload << endl;
        file.close();
    }
};


int main() {
    Technician t(1, "Ravi", "9876543210", "Mobile");
    t.addJob();
    t.display();
    t.save();

    Person* p = new Technician(2, "Kumar", "9123456780", "Laptop");
    p->display();      // calls Technician's display()
    delete p;
    return 0;
}