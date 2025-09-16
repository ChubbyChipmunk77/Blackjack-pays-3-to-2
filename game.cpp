#include<bits/stdc++.h>
using namespace std;

class Cricketer {
    public:
    string name;
    string country;
    int age;
    int runs;

    void show(){
        cout << name << " From " << country << "has scored " << runs;
    }
};

class UserDetails{
    public:
        string name;
        int passKey;
    UserDetails(string name, int passKey){
        name = name;
        passKey = passKey;
    }
    vector<string> notes;
    bool logIn;
    
    void write(string note){
        notes.push_back(note);
    }

    void readAll() {
        for(const auto& it: notes){
            cout << it << endl;
        }
    }

    void readLast(){
        cout << notes.back() << endl;
    }

    void logOut(){
        logIn = false;
    }
};

vector<UserDetails> PlayerData;

pair<string, int> createUser(){
    string name;
    int passKey;
    cout << "Enter username" << endl;
    cin >> name;
    cout << "Enter a numeric passkey" << endl;
    cin >> passKey;
    UserDe
}

pair<string, int> userLogin(){
    string name;
    int passKey;
    cout << "Enter username" << endl;
    cin >> name;
    cout << "Enter a numeric passkey" << endl;
    cin >> passKey;
}

int main(){
    string name;
    string text;
    int logIn;
    int passKey;
    string inpcmd = "start";
    while (inpcmd == "start"){
        int usinp;
        cout << "Create User [1]/ Log In [2]" << endl;
        cin >> usinp;
        switch (usinp){
            case 1:

                
        }
        

        
    }




}
