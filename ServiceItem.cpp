#include <iostream>
#include <fstream>
#include <string>
class ServiceItem{
    private:
    int itemid;
    int customerid;
    string type;
    string brandmodel;
    string serialno;
    string issues;
    string accessories;
    string condition;
    public:
    ServiceItem(){
        itemid=0;
        customerid=0;
        type="";
        brandmodel="";
        serialno="";
        issues="";
        accessories="";
        condition="";
    }
    ServiceItem(int id,int custid,string t,string bm,string sn,string iss, string acc,string cond){
        itemid=id;
        customerid=custid;
        type=t;
        brandmodel=bm;
        serialno=sn;
        issues=iss;
        accessories=acc;
        condition=cond;
    }

    int getid() const { 
        return itemid;
    }
    void display() const{
        cout<<"ItemID            :"<<itemid<<endl;
        cout<<"CustomerID        :"<<customerid<<endl;
        cout<<"Type              :"<<type<<endl;
        cout<<"brand/model       :"<<brandmodel<<endl;
        cout<<"Serial number     :"<<serialno<<endl;
        cout<<"Issues            :"<<issues<<endl;
        cout<<"Accessories       :"<<accessories<<endl;
        cout<<"Condition         :"<<condition<<endl;
    }
    void save() const {
        ofstream file("serviceitems.txt",ios::app);
        file<<itemid<<"|"<<customerid<<"|"<<type<<"|"<<brandmodel<<"|"<<serialno<<"|"<<issues<<"|"<<accessories<<"|"<<condition<<endl;
        file.close();
    }
};

int main(){
    ServiceItem item(1,101,"Mobile","Samsung A52","SN12345","Screen not working","Charger","Scratches on back");
    item.display();
    item.save();
    cout<<"Saved item id="<<item.getid()<<endl;
    return 0;
}