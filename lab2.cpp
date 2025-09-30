#include <iostream>
using namespace std;

struct User {
    string username;
    string password;
    string role;
    User* next;

    User(const string& u, const string& p, const string& r = "viewer") { 
        username = u;
        password = p;
        role = r;
        next = nullptr;
    }
};

bool insertUser(User*& head, const string& username, const string& password, const string& role = "viewer");
User* findUser(User* head, const string& username);
bool authenticate(User* head, const string& username, const string& password);

int main() {

    return 0;
}

bool insertUser(User*& head, const string& username, const string& password, const string& role = "viewer") { 
        if (findUser(head, username) != nullptr) { 
            return false; 
        } 
        User* newUser = new User(username, password, role); 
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

bool authenticate(User* head, const string& username, const string& password){
    User* u = findUser(head, username);
    return (u && u->password == password);
}