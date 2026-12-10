#ifndef SERVICEITEM_H
#define SERVICEITEM_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <ctime>
#include <stdexcept>
using namespace std;

class ServiceItem {
private:
    int itemId;
    int customerId;
    string type;
    string brandModel;
    string serialNumber;
    string issue;
    string accessories;
    string condition;
    string intakeDate;        // YYYY-MM-DD

    static string today() {
        time_t t = time(nullptr);
        char buf[11];
        strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&t));
        return string(buf);
    }

    static bool validDate(const string& d) {
        if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
        for (int i = 0; i < 10; i++)
            if (i != 4 && i != 7 && (d[i] < '0' || d[i] > '9')) return false;
        int m = stoi(d.substr(5, 2)), day = stoi(d.substr(8, 2));
        return m >= 1 && m <= 12 && day >= 1 && day <= 31;
    }

public:
    ServiceItem() {
        itemId = 0;
        customerId = 0;
        type = "";
        brandModel = "";
        serialNumber = "";
        issue = "";
        accessories = "";
        condition = "";
        intakeDate = "";
    }

    // date is optional: if it is not given, today's date is used
    ServiceItem(int id, int custId, string t, string bm, string sn,
                string iss, string acc, string cond, string date = "") {
        if (id <= 0 || custId <= 0)
            throw invalid_argument("Item ID and Customer ID must be positive");
        if (t.empty() || bm.empty() || sn.empty() || iss.empty())
            throw invalid_argument("Type, brand/model, serial number and issue are required");
        if (date.empty())
            date = today();
        if (!validDate(date))
            throw invalid_argument("Invalid intake date, use YYYY-MM-DD");
        itemId = id;
        customerId = custId;
        type = t;
        brandModel = bm;
        serialNumber = sn;
        issue = iss;
        accessories = acc;
        condition = cond;
        intakeDate = date;
    }

    // getters
    int getId() const { return itemId; }
    int getCustomerId() const { return customerId; }
    string getIssue() const { return issue; }
    string getSerialNumber() const { return serialNumber; }
    string getIntakeDate() const { return intakeDate; }

    void display() const {
        cout << "Item ID        : " << itemId << endl;
        cout << "Customer ID    : " << customerId << endl;
        cout << "Type           : " << type << endl;
        cout << "Brand/Model    : " << brandModel << endl;
        cout << "Serial Number  : " << serialNumber << endl;
        cout << "Issue          : " << issue << endl;
        cout << "Accessories    : " << accessories << endl;
        cout << "Condition      : " << condition << endl;
        cout << "Intake Date    : " << intakeDate << endl;
    }

    void save() const {
        ofstream file("serviceitems.txt", ios::app);
        if (!file)
            throw runtime_error("Cannot open serviceitems.txt");
        file << itemId << "|" << customerId << "|" << type << "|" << brandModel << "|"
             << serialNumber << "|" << issue << "|" << accessories << "|"
             << condition << "|" << intakeDate << endl;
        file.close();
    }

    // rebuilds one item from a line of serviceitems.txt
    static ServiceItem fromLine(const string& line) {
        vector<string> f;
        string tok;
        istringstream in(line);
        while (getline(in, tok, '|')) f.push_back(tok);
        if (f.size() < 9)
            throw runtime_error("Corrupt service item record");
        return ServiceItem(stoi(f[0]), stoi(f[1]), f[2], f[3], f[4], f[5], f[6], f[7], f[8]);
    }
};

#endif

// Small test of the class (delete when joining with other files)
int main() {
    try {
        ServiceItem item(1, 101, "Mobile", "Samsung A52", "SN12345",
                         "Screen not working", "Charger", "Scratches on back");
        item.display();
        item.save();
        cout << "Saved item id=" << item.getId() << endl;
        ServiceItem bad(2, 101, "", "Dell", "SN9", "No power", "", "");
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    return 0;
}