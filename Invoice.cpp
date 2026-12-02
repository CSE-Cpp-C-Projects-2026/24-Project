#include <iostream>
#include <fstream>
#include <string>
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
        invoiceId = id;
        jobId = job;
        labour = l;
        parts = p;
        otherCharges = o;
        paid = 0.0; 
    }
    double total() const {
        return labour + parts + otherCharges;
    }
    void recordPayment(double amount) {
        paid = paid + amount;
    }
    double balance() const {
        return total() - paid;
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
    }
    void save() const {
        ofstream file("invoices.txt", ios::app);
        file << invoiceId << "|" << jobId << "|" << labour << "|" << parts << "|" << otherCharges << "|" << paid << endl;
        file.close();
    }
};
int main() {
    Invoice inv(1, 1, 500.0, 450.0, 50.0);
    inv.recordPayment(600.0);
    inv.display();
    inv.save();
    return 0;
}