 #include <iostream>
#include <fstream>
#include <string>
using namespace std;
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
        partId = id;
        name = n;
        quantity = q;
        reorderLevel = r;
        cost = c;
    }
    void addPart(int count) {
        quantity = quantity + count;
    }
    void reduceStock(int count) {
        if (count > quantity) {
            cout << "Not enough stock!" << endl;
        } else {
            quantity = quantity - count;
        }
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
    }
    void save() const {
        ofstream file("parts.txt", ios::app);
        file << partId << "|" << name << "|" << quantity << "|"
             << reorderLevel << "|" << cost << endl;
        file.close();
    }
};
int main() {
    Part p(1, "Mobile Battery", 10, 3, 450.0);
    p.display();
    p.reduceStock(8);
    if (p.isLowStock()) {
        cout << "Warning: stock is low!" << endl;
    }
    p.save();
    return 0;
}