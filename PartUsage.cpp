#ifndef PARTUSAGE_H
#define PARTUSAGE_H

#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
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
        if (qty <= 0)
            throw invalid_argument("Quantity must be positive");   // CHANGE 1
        jobId = job;
        partId = part;
        qtyUsed = qty;
        confirmed = false;   // not confirmed yet
    }

    int getJobId() const { return jobId; }          // CHANGE 2 (new getter)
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
        cout << "Job ID      : " << jobId << endl;
        cout << "Part ID     : " << partId << endl;
        cout << "Qty Used    : " << qtyUsed << endl;
        cout << "Confirmed   : " << (confirmed ? "Yes" : "No") << endl;
    }
    // Save at the end of a text file (one record per line, separated by |)
    void save() const {
        ofstream file("partusage.txt", ios::app);
        if (!file)                                                  // CHANGE 3
            throw runtime_error("Cannot open partusage.txt");
        file << jobId << "|" << partId << "|" << qtyUsed << "|"
             << confirmed << endl;
        file.close();
    }
};
// CHANGE 4: the test main() was deleted from here
#endif