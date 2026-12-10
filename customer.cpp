#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include "Person.cpp"
using namespace std;

class Customer : public Person
{
private:
    string address;

public:
    Customer() : Person()
    {
        address = "";
    }

    Customer(int id, string n, string p, string a) : Person(id, n, p)
    {
        if (a.empty())
            throw invalid_argument("Address is required");
        address = a;
    }

    // reads customer details from the keyboard (diagram: addCustomer)
    void addCustomer()
    {
        string idText, n, p, a;
        cout << "Enter Customer ID: ";
        getline(cin, idText);
        int newId;
        try {
            newId = stoi(idText);
        } catch (...) {
            throw invalid_argument("Customer ID must be a number");
        }
        cout << "Enter Customer Name: ";
        getline(cin, n);
        cout << "Enter Phone Number: ";
        getline(cin, p);
        cout << "Enter Address: ";
        getline(cin, a);
        *this = Customer(newId, n, p, a);   // constructor validates everything
    }

    string getAddress() const { return address; }

    void setPhone(string p)
    {
        if (!isValidPhone(p))
            throw invalid_argument("Phone must be 7 to 15 digits");
        phone = p;
    }

    void setAddress(string a)
    {
        if (a.empty())
            throw invalid_argument("Address is required");
        address = a;
    }

    void display() const override
    {
        cout << "\n--- Customer Details ---\n";
        cout << "Customer ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
        cout << "Address: " << address << endl;
    }

    // appends one record to customers.txt, fields separated by |
    void save() const
    {
        ofstream file("customers.txt", ios::app);
        if (!file)
            throw runtime_error("Cannot open customers.txt");
        file << id << "|" << name << "|" << phone << "|" << address << endl;
        file.close();
    }
};

#endif

// Small test of the class (delete when joining with other files)
int main()
{
    try {
        Customer c1;
        c1.addCustomer();
        c1.display();
        c1.save();
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    return 0;
}