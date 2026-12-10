#ifndef DELIVERY_H
#define DELIVERY_H

#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
using namespace std;

class Delivery {
private:
    int deliveryId;
    int jobId;
    string deliveryDate;     // use format YYYY-MM-DD
    string receivedBy;
    bool acknowledged;

public:
    Delivery() {
        deliveryId = 0;
        jobId = 0;
        deliveryDate = "";
        receivedBy = "";
        acknowledged = false;
    }

    Delivery(int id, int job, string date, string name) {
        if (id <= 0 || job <= 0)
            throw invalid_argument("Delivery ID and Job ID must be positive");
        if (date.empty() || name.empty())
            throw invalid_argument("Delivery date and receiver name are required");
        deliveryId = id;
        jobId = job;
        deliveryDate = date;
        receivedBy = name;
        acknowledged = false;
    }

    int getDeliveryId() const { return deliveryId; }
    int getJobId() const { return jobId; }
    string getDeliveryDate() const { return deliveryDate; }
    bool isAcknowledged() const { return acknowledged; }

    void acknowledge() {
        if (acknowledged)
            throw logic_error("Delivery already acknowledged");
        acknowledged = true;
    }

    void display() const {
        cout << "Delivery ID    : " << deliveryId << endl;
        cout << "Job ID         : " << jobId << endl;
        cout << "Date           : " << deliveryDate << endl;
        cout << "Received By    : " << receivedBy << endl;
        cout << "Acknowledged   : " << (acknowledged ? "Yes" : "No") << endl;
    }

    void save() const {
        ofstream file("deliveries.txt", ios::app);
        if (!file)
            throw runtime_error("Cannot open deliveries.txt");
        file << deliveryId << "|" << jobId << "|" << deliveryDate << "|"
             << receivedBy << "|" << acknowledged << endl;
        file.close();
    }
};

#endif