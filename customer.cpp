#include<iostream>
#include<string>
using namespace std;
class Customer
{
private:
    string customerId,name,phone,address;
public:
    Customer()
    {
        customerId="";
        name="";
        phone="";
        address="";
    }
    Customer(string id,string n,string p,string a)
    {
        customerId=id;
        name=n;
        phone=p;
        address=a;
    }
    void getDetails()
    {
        cout<<"Enter Customer ID: ";
        getline(cin,customerId);
        cout<<"Enter Customer Name: ";
        getline(cin,name);
        cout<<"Enter Phone Number: ";
        getline(cin,phone);
        cout<<"Enter Address: ";
        getline(cin,address);
    }
    void displayDetails() const
    {
        cout<<"\n--- Customer Details ---\n";
        cout<<"Customer ID: "<<customerId<<endl;
        cout<<"Name: "<<name<<endl;
        cout<<"Phone: "<<phone<<endl;
        cout<<"Address: "<<address<<endl;
    }
};
int main()
{
    Customer c1;
    c1.getDetails();
    c1.displayDetails();
    return 0;
}