#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;


struct Contact {
    string name;
    string phone;
    string email;

    Contact* prev;
    Contact* next;

    Contact(string n, string p, string e) {
        name = n;
        phone = p;
        email = e;

        prev = nullptr;
        next = nullptr;
    }
};


class ContactList {
private:
    Contact* head;
    Contact* tail;

public:
    ContactList() {
        head = nullptr;
        tail = nullptr;
    }

    
    void addContact(Contact* contact) {

        if (contact == nullptr) {
            return;
        }

        if (head == nullptr) {
            head = contact;
            tail = contact;
            return;
        }

        if (contact->name < head->name) {
            contact->next = head;
            head->prev = contact;
            head = contact;
            return;
        }

        Contact* current = head;

        while (current->next != nullptr &&
            current->next->name < contact->name) {
            current = current->next;
        }

        contact->next = current->next;
        contact->prev = current;

        if (current->next != nullptr) {
            current->next->prev = contact;
        }
        else {
            tail = contact;
        }

        current->next = contact;
    }

    
    void displayAll() {

        if (head == nullptr) {
            cout << "Contact List is empty." << endl;
            return;
        }

        Contact* current = head;

        cout << "\n===== All Contacts (A-Z) =====\n";

        while (current != nullptr) {

            cout << "Name: " << current->name << endl;
            cout << "Phone: " << current->phone << endl;
            cout << "Email: " << current->email << endl;

            cout << "----------------------\n";

            current = current->next;
        }
    }

    
    void deleteContact(Contact* contact) {

        if (contact == nullptr) {
            return;
        }

        if (contact == head) {
            head = contact->next;
        }
        else {
            contact->prev->next = contact->next;
        }

        if (contact == tail) {
            tail = contact->prev;
        }
        else {
            contact->next->prev = contact->prev;
        }

        contact->prev = nullptr;
        contact->next = nullptr;
    }


    ~ContactList() {
    Contact* cur = head;
    while (cur != nullptr) {
        Contact* nxt = cur->next;
        delete cur;
        cur = nxt;
        }
    }
};

class PhoneTable_GX {
private:
    unordered_map<string,Contact*> table;

public:
    Contact* search (const string& phone) const{

        auto it = table.find(phone);

        if (it != table.end()) {
        return (it->second);
        }

        return(nullptr);
        
    }

    bool add(Contact* c){

        return(table.emplace(c->phone,c)).second;
    }

    Contact* remove (const string& phone) {
        auto it = table.find(phone);

        if (it == table.end()) {
            return nullptr;
        }
        
        Contact* ptr = it ->second;
        
        table.erase(it);

        return ptr;

    }

};

