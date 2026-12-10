#ifndef PART_H
#define PART_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstring>
#include <stdexcept>
using namespace std;

// Fixed-size record used for the binary file (parts.dat)
struct PartRecord {
    int partId;
    char name[50];
    int quantity;
    int reorderLevel;
    double cost;
};

class Part {
private:
    int partId;
    string name;
    int quantity;
    int reorderLevel;
    double cost;

public:
    Part() {
        partId = 0;
        name = "";
        quantity = 0;
        reorderLevel = 0;
        cost = 0.0;
    }

    Part(int id, string n, int q, int r, double c) {
        if (id <= 0)
            throw invalid_argument("Part ID must be positive");
        if (n.empty())
            throw invalid_argument("Part name is required");
        if (q < 0 || r < 0)
            throw invalid_argument("Quantity and reorder level cannot be negative");
        if (c <= 0)
            throw invalid_argument("Cost must be greater than zero");
        partId = id;
        name = n;
        quantity = q;
        reorderLevel = r;
        cost = c;
    }

    // getters (needed by PartUsage, RepairJob and reports)
    int getPartId() const { return partId; }
    string getName() const { return name; }
    int getQuantity() const { return quantity; }
    int getReorderLevel() const { return reorderLevel; }
    double getCost() const { return cost; }

    void addPart(int count) {
        if (count <= 0)
            throw invalid_argument("Restock quantity must be positive");
        quantity = quantity + count;
    }

    void reduceStock(int count) {
        if (count <= 0)
            throw invalid_argument("Quantity must be positive");
        if (count > quantity)
            throw logic_error("Not enough stock! Only " + to_string(quantity) + " available");
        quantity = quantity - count;
    }

    bool isLowStock() const {
        return quantity <= reorderLevel;
    }

    void display() const {
        cout << "Part ID       : " << partId << endl;
        cout << "Name          : " << name << endl;
        cout << "Quantity      : " << quantity << endl;
        cout << "Reorder Level : " << reorderLevel << endl;
        cout << "Cost          : " << cost << endl;
        if (isLowStock())
            cout << "** LOW STOCK **" << endl;
    }

    // text file: one record per line, separated by |
    void save() const {
        ofstream file("parts.txt", ios::app);
        if (!file)
            throw runtime_error("Cannot open parts.txt");
        file << partId << "|" << name << "|" << quantity << "|"
             << reorderLevel << "|" << cost << endl;
        file.close();
    }

    static Part fromLine(const string& line) {
        vector<string> f;
        string tok;
        istringstream in(line);
        while (getline(in, tok, '|')) f.push_back(tok);
        if (f.size() < 5)
            throw runtime_error("Corrupt part record");
        return Part(stoi(f[0]), f[1], stoi(f[2]), stoi(f[3]), stod(f[4]));
    }

    // binary file support (parts.dat)
    PartRecord toRecord() const {
        PartRecord r;
        memset(&r, 0, sizeof(r));
        r.partId = partId;
        strncpy(r.name, name.c_str(), sizeof(r.name) - 1);
        r.quantity = quantity;
        r.reorderLevel = reorderLevel;
        r.cost = cost;
        return r;
    }

    static Part fromRecord(const PartRecord& r) {
        return Part(r.partId, string(r.name), r.quantity, r.reorderLevel, r.cost);
    }
};

#endif

// Small test of the class (delete when joining with other files)
int main() {
    try {
        Part p(1, "Mobile Battery", 10, 3, 450.0);
        p.display();
        p.reduceStock(7);                 // exactly leaves 3 -> allowed
        if (p.isLowStock()) {
            cout << "Warning: stock is low!" << endl;
        }
        p.save();
        p.reduceStock(8);                 // more than available -> exception
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    return 0;
}