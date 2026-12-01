#include <iostream>
#include<fstream>
#include<string>
using namespace std;

class Delivery {
    private:
    int deliveryid;
    int jobid;
    string deliveryDate;
    string recievedBy;
    bool acknowledged;

    public:
    Delivery(){
        deliveryid=0;
        jobid=0;
        deliveryDate="";
        recievedBy="";
        acknowledged=false;
    }
    Delivery(int id, int job, string date, string name){
        deliveryid=id;
        jobid=job;
        deliveryDate=date;
        recievedBy=name
        acknowledged=false;
    }
    void acknowledge(){
        acknowledged= true;
    }
    void display() const {
        cout<<"Delivery ID     :"<<deliveryid<<endl;
        cout<<"Job ID          :"<<jobid<<endl;
        cout<<"Date            :"<<deliveryDate<<endl;
        cout<<"Received By     :"<<recievedBy<<endl;
        cout<<"Acknowledged    :"<<(acknowledged?"Yes : No")<<endl;
    }
    void save() const{
        ofstream file("deliveries.txt", ios::app);
        file<<deliveryid<<"|"<<jobid<<"|"<<deliveryDate<<"|"<<recievedBy<<"|"<<acknowledged<<endl;
        file.close();
    }
};

int main(){
    Delivery d(1,1,"01-12-2026","Ram");
    d.display();
    d.acknowledge();
    d.display();
    d.save();
    return 0;
}