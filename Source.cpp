#include <iostream>
#include <string>
using namespace std;

// Contact Structure
struct Contact_GX {
    string name;
    string phone;
    string email;

    Contact_GX* prev;
    Contact_GX* next;

    Contact_GX(string n, string p, string e) {
        name = n;
        phone = p;
        email = e;

        prev = nullptr;
        next = nullptr;
    }
};

// Doubly Linked List
class ContactList_GX {
private:
    Contact_GX* head;
    Contact_GX* tail;

public:
    ContactList_GX() {
        head = nullptr;
        tail = nullptr;
    }

    // Add Contact in alphabetical order
    void addContact(Contact_GX* contact) {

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

        Contact_GX* current = head;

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

    // Display all contacts
    void displayAll() {

        if (head == nullptr) {
            cout << "Contact List is empty." << endl;
            return;
        }

        Contact_GX* current = head;

        cout << "\n===== All Contacts (A-Z) =====\n";

        while (current != nullptr) {

            cout << "Name: " << current->name << endl;
            cout << "Phone: " << current->phone << endl;
            cout << "Email: " << current->email << endl;

            cout << "----------------------\n";

            current = current->next;
        }
    }

    // Delete Contact from the list
    void deleteContact(Contact_GX* contact) {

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
};
