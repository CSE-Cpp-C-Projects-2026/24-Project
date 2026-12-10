#ifndef INVOICE_H
#define INVOICE_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

class Invoice {
private:
    int invoiceId;
    int jobId;
    double labour;
    double parts;
    double otherCharges;
    double paid;

public:
    Invoice() {
        invoiceId = 0;
        jobId = 0;
        labour = 0.0;
        parts = 0.0;
        otherCharges = 0.0;
        paid = 0.0;
    }

    Invoice(int id, int job, double l, double p, double o) {
        if (id <= 0 || job <= 0)
            throw invalid_argument("Invoice ID and Job ID must be positive");
        if (l < 0 || p < 0 || o < 0)
            throw invalid_argument("Charges cannot be negative");
        invoiceId = id;
        jobId = job;
        labour = l;
        parts = p;
        otherCharges = o;
        paid = 0.0;
    }

    // getters
    int getInvoiceId() const { return invoiceId; }
    int getJobId() const { return jobId; }
    double getPaid() const { return paid; }

    double total() const {
        return labour + parts + otherCharges;
    }

    double balance() const {
        return total() - paid;
    }

    bool isPaid() const {
        return balance() < 0.005;
    }

    // partial payments are allowed, but not zero, negative or more than the balance
    void recordPayment(double amount) {
        if (amount <= 0)
            throw invalid_argument("Payment must be greater than zero");
        if (amount > balance() + 0.005)
            throw logic_error("Payment is more than the outstanding balance");
        paid = paid + amount;
    }

    // operator overloading: inv += 500;  does the same as recordPayment(500)
    Invoice& operator+=(double amount) {
        recordPayment(amount);
        return *this;
    }

    void display() const {
        cout << "Invoice ID    : " << invoiceId << endl;
        cout << "Job ID        : " << jobId << endl;
        cout << "Labour        : " << labour << endl;
        cout << "Parts         : " << parts << endl;
        cout << "Other Charges : " << otherCharges << endl;
        cout << "Total         : " << total() << endl;
        cout << "Paid          : " << paid << endl;
        cout << "Balance       : " << balance() << endl;
        if (isPaid())
            cout << "[PAID IN FULL]" << endl;
    }

    void save() const {
        ofstream file("invoices.txt", ios::app);
        if (!file)
            throw runtime_error("Cannot open invoices.txt");
        file << invoiceId << "|" << jobId << "|" << labour << "|" << parts << "|"
             << otherCharges << "|" << paid << endl;
        file.close();
    }

    // rebuilds one invoice from a line of invoices.txt
    static Invoice fromLine(const string& line) {
        vector<string> f;
        string tok;
        istringstream in(line);
        while (getline(in, tok, '|')) f.push_back(tok);
        if (f.size() < 6)
            throw runtime_error("Corrupt invoice record");
        Invoice inv(stoi(f[0]), stoi(f[1]), stod(f[2]), stod(f[3]), stod(f[4]));
        inv.paid = stod(f[5]);
        return inv;
    }
};

#endif

// Small test of the class (delete when joining with other files)
int main() {
    try {
        Invoice inv(1, 1, 500.0, 450.0, 50.0);
        inv.recordPayment(600.0);          // partial payment
        inv.display();
        inv.save();
        inv.recordPayment(500.0);          // more than the balance of 400 -> error
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    return 0;
}