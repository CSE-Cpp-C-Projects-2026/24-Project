#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class PartUsage {
private:
    int jobId;        
    int partId;    
    int qtyUsed;    
    bool confirmed;   

public:
    PartUsage() {
        jobId = 0;
        partId = 0;
        qtyUsed = 0;
        confirmed = false;
    }

    // Parameterized constructor
    PartUsage(int job, int part, int qty) {
        jobId = job;
        partId = part;
        qtyUsed = qty;
        confirmed = false;   // not confirmed yet
    }

    int getPartId() const { return partId; }
    int getQtyUsed() const { return qtyUsed; }
    bool isConfirmed() const { return confirmed; }

    void confirm() {
        if (confirmed) {
            cout << "Already confirmed!" << endl;
        } else {
            confirmed = true;
        }
    }

    // Show the details
    void display() const {
        cout << "Job ID        : " << jobId << endl;
        cout << "Part ID       : " << partId << endl;
        cout << "Qty Used      : " << qtyUsed << endl;
        cout << "Confirmed     : " << (confirmed ? "Yes" : "No") << endl;
    }

    // Save at the end of a text file (one record per line, separated by |)
    void save() const {
        ofstream file("partusage.txt", ios::app);
        file << jobId << "|" << partId << "|" << qtyUsed << "|"
             << confirmed << endl;
        file.close();
    }
};

// Small test of the class (delete when joining with other files)
int main() {
    PartUsage u(1, 1, 2);
    u.display();
    u.confirm();
    u.display();
    u.save();
    return 0;
}