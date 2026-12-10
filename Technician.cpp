#ifndef TECHNICIAN_H
#define TECHNICIAN_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include "Person.cpp"          // Person class now lives in Person.cpp
using namespace std;

class Technician : public Person {
private:
    string skills;
    bool available;
    int workload;

public:
    static constexpr int MAX_WORKLOAD = 5;     // most open jobs one technician can hold

    // Default constructor
    Technician() : Person() {
        skills = "";
        available = true;
        workload = 0;
    }

    // Parameterized constructor (first three values go to Person)
    Technician(int i, string n, string p, string s) : Person(i, n, p) {
        if (s.empty())
            throw invalid_argument("Skills are required");
        skills = s;
        available = true;
        workload = 0;
    }

    // getters
    string getSkills() const { return skills; }
    int getWorkload() const { return workload; }

    bool isAvailable() const {
        return available;
    }

    void setAvailable(bool status) {
        available = status;
    }

    // available AND not already at full workload
    bool canTakeJob() const {
        return available && workload < MAX_WORKLOAD;
    }

    // Give a new job to this technician
    void addJob() {
        if (!available)
            throw logic_error("Technician is not available");
        if (workload >= MAX_WORKLOAD)
            throw logic_error("Technician already has the maximum workload of " + to_string(MAX_WORKLOAD));
        workload = workload + 1;
    }

    // Called when a job is delivered or reassigned
    void finishJob() {
        if (workload > 0)
            workload = workload - 1;
    }

    // Own version of display() (overrides the Person one)
    void display() const override {
        cout << "Technician ID : " << id << endl;
        cout << "Name          : " << name << endl;
        cout << "Phone         : " << phone << endl;
        cout << "Skills        : " << skills << endl;
        cout << "Available     : " << (available ? "Yes" : "No") << endl;
        cout << "Workload      : " << workload << " / " << MAX_WORKLOAD << endl;
    }

    // Save at the end of a text file (one technician per line, separated by |)
    void save() const {
        ofstream file("technicians.txt", ios::app);
        if (!file)
            throw runtime_error("Cannot open technicians.txt");
        file << id << "|" << name << "|" << phone << "|" << skills << "|"
             << available << "|" << workload << endl;
        file.close();
    }

    // rebuilds one technician from a line of technicians.txt
    static Technician fromLine(const string& line) {
        vector<string> f;
        string tok;
        istringstream in(line);
        while (getline(in, tok, '|')) f.push_back(tok);
        if (f.size() < 6)
            throw runtime_error("Corrupt technician record");
        Technician t(stoi(f[0]), f[1], f[2], f[3]);
        t.available = (f[4] == "1");
        t.workload = stoi(f[5]);
        return t;
    }
};

#endif

// Small test of the class (delete when joining with other files)
int main() {
    try {
        Technician t(1, "Ravi", "9876543210", "Mobile");
        t.addJob();
        t.display();
        t.save();

        Person* p = new Technician(2, "Kumar", "9123456780", "Laptop");
        p->display();               // calls Technician's display()
        delete p;

        Technician busy(3, "Anu", "9000000003", "TV");
        for (int i = 0; i < 6; i++)  // the 6th job is more than the capacity of 5
            busy.addJob();
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    return 0;
}