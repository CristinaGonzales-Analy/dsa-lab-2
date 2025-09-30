#include <iostream>
#include <vector>
using namespace std;

struct User {
    string username;
    string password;
    vector<string> permissions;
    User* next;

    User(const string& u, const string& p, vector<string> perms = {"view"}) { 
        username = u;
        password = p;
        permissions = perms;
        next = nullptr;
    }
};

bool insertUser(User*& head, const string& username, const string& password, const vector<string>& perms);
User* findUser(User* head, const string& username);
bool authorize(User* head, const string& username, const string& action);

int main() {
    User* head = nullptr;

    insertUser(head, "Katy", "777", {"view", "edit", "create"});
    insertUser(head, "Perry", "888", {"view", "edit"});

    cout << "Katy authorization: " << authorize(head, "Katy", "edit") << endl;
    cout << "Perry authorization: " << authorize(head, "Perry", "view") << endl;

    return 0;
}

bool insertUser(User*& head, const string& username, const string& password, const vector<string>& perms) { 
        if (findUser(head, username) != nullptr) { 
            return false; 
        } 
        User* newUser = new User(username, password, perms); 
        newUser->next = head; 
        head = newUser; 
        return true;
}

User* findUser(User* head, const string& username) {
    while (head) { 
        if (head->username == username) 
        return head; 
        head = head->next; 
    } return nullptr;
}

bool authorize(User* head, const string& username, const string& action){
    User* u = findUser(head, username);
    if(!u) 
    return false;
    for(const string& perm: u->permissions) {
        if (perm == action) 
        return true;
    } return false;
}