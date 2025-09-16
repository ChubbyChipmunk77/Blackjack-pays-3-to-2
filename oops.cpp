#include <bits/stdc++.h>
using namespace std;

class my_info{
    public:
        int age;
        string name;
        my_info(int a, string b);
        ~my_info();
};

my_info::my_info(int a, string b) {
    age = a;
    name = b;
}

my_info::~my_info() {
    // No need to explicitly destroy primitive types or standard library objects
    // They are automatically cleaned up when they go out of scope
}

class Surname {
    public: 
        string name = "@chitkara.edu.in";
};

class student: public Surname{
    public:
        string pos = "_student";
};

class username: public student{
    public:
        void displayUsername(string firstname){
            cout << firstname + pos + name << endl;
        }
};

class info_dump {
    public:
        int age;
        int wealth;
        string name;
        info_dump(int age, int wealth, string name);
        ~info_dump();

        void show_info();
};

info_dump::info_dump(int age, int wealth, string name){
    this -> age = age;
    this -> wealth = wealth;
    this -> name = name;
}

info_dump::~info_dump(){}
void info_dump::show_info() {
    cout << "The name is " << name << endl;
    cout << "The age is " << age << endl;
    cout << "The wealth is " << wealth << endl;
}

class abstra_test {
    public:
        virtual void printAge() = 0;
        virtual void printName() = 0;
        virtual void printSkill() = 0;
};

class printInfo: public abstra_test {
    private:
        int age;
        string name;
        string skills;
    public:
        printInfo(int age, string skills, string name) : age(age), skills(skills), name(name) {}
        void printAge() {
            cout << "Age: " << age << endl;
        }
        void printName() {
            cout << "Name: " << name << endl;
        }
        void printSkill() {
            cout << "Skills: " << skills << endl;
        }
};

class lvl0 {
    public:
        string lvl0detail;
        lvl0(string inp){
            lvl0detail = inp;
        }
};

class lvl1 {
    public:
        string lvl1detail;
        lvl1(string inp){
            lvl1detail = inp;
        }
};

class lvl2 {
    public:
        string lvl2detail;
        lvl2(string inp){
            lvl2detail = inp;
        }
};

class finalLvl: public lvl0, lvl1, lvl2 {
    public:
        string finalLvldetail;
        finalLvl(string inp0, string inp1, string inp2, string finalinp) : lvl0(inp0) , lvl1(inp1) , lvl2(inp2) , finalLvldetail(finalinp) {}

        void showDetails(){
          cout << "The details of all the inputs are" << lvl0detail << ' ' << lvl1detail << ' ' << 
            lvl2detail << ' ' << finalLvldetail << ' ' << endl;
        }   
};

int main(){
    cout << "Hello world" << endl;
    // username user;
    // user.displayUsername("Fanibhushan");
    // info_dump info1 = info_dump(43, 5000000, "Fanibhushan");
    // info1.show_info();
    printInfo info1 = printInfo(21, "coding vibing music art", "Fanibhushan");
    info1.printAge();
    info1.printName();
    info1.printSkill();
    finalLvl objEnd = finalLvl(" level 0" , "level 1", "level 2", "final level");
    objEnd.showDetails();
}

