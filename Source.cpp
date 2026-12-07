#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <cctype>
#include <stack>
using namespace std;

// Convert name to lowercase for case-insensitive comparison.
string lowerName(string name) {
    for (int i = 0; i < (int)name.length(); i++) {
        name[i] = (char)tolower((unsigned char)name[i]);
    }
    return name;
}
// ==================== PERSON 1: CONTACT ====================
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

bool contactLess(Contact* first, Contact* second) {
    string name1 = lowerName(first->name);
    string name2 = lowerName(second->name);

    if (name1 != name2) {
        return name1 < name2;
    }

    return first->phone < second->phone;
}
// ==================== PERSON 1: DOUBLY LINKED LIST ====================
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

        contact->prev = nullptr;
        contact->next = nullptr;

        if (head == nullptr) {
            head = contact;
            tail = contact;
            return;
        }

        if (contactLess(contact, head)) {
            contact->next = head;
            head->prev = contact;
            head = contact;
            return;
        }

        Contact* current = head;

        while (current->next != nullptr &&
            contactLess(current->next, contact)) {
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
    // Remove the contact from the list only.
    // The Contact object itself is not deleted here.
    void deleteContact(Contact* contact) {
        if (contact == nullptr) {
            return;
        }

        if (contact == head) {
            head = contact->next;
        }
        else if (contact->prev != nullptr) {
            contact->prev->next = contact->next;
        }

        if (contact == tail) {
            tail = contact->prev;
        }
        else if (contact->next != nullptr) {
            contact->next->prev = contact->prev;
        }

        contact->prev = nullptr;
        contact->next = nullptr;
    }

    void displayAll() {
        if (head == nullptr) {
            cout << "Contact List is empty.\n";
            return;
        }

        Contact* current = head;

        cout << "\n=== All Contacts (A-Z) ===\n";

        while (current != nullptr) {
            cout << current->name << " | "
                << current->phone << " | "
                << current->email << "\n";

            current = current->next;
        }

        cout << "==========================\n";
    }

    vector<Contact*> getAllContacts() {
        vector<Contact*> contacts;
        Contact* current = head;

        while (current != nullptr) {
            contacts.push_back(current);
            current = current->next;
        }

        return contacts;
    }
    // This list owns the Contact objects.
    ~ContactList() {
        Contact* current = head;

        while (current != nullptr) {
            Contact* nextContact = current->next;
            delete current;
            current = nextContact;
        }
    }

    ContactList(const ContactList&) = delete;
    ContactList& operator=(const ContactList&) = delete;
};
// ==================== PERSON 2: HASH TABLE ====================
class PhoneTable {
private:
    unordered_map<string, Contact*> table;

public:
    Contact* search(const string& phone) const {
        auto it = table.find(phone);

        if (it != table.end()) {
            return it->second;
        }

        return nullptr;
    }

    bool add(Contact* contact) {

        return (table.emplace(contact->phone, contact).second);
    }

    Contact* remove(const string& phone) {
        auto it = table.find(phone);

        if (it == table.end()) {
            return nullptr;
        }

        Contact* contact = it->second;
        table.erase(it);

        return contact;
    }
};
// ==================== PERSON 3: BINARY SEARCH TREE ====================
struct TreeNode {
    Contact* contact;
    TreeNode* left;
    TreeNode* right;

    TreeNode(Contact* c) {
        contact = c;
        left = nullptr;
        right = nullptr;
    }
};

class NameBST {
private:
    TreeNode* root;

    TreeNode* insertNode(TreeNode* node, Contact* contact) {
        if (node == nullptr) {
            return new TreeNode(contact);
        }

        if (contactLess(contact, node->contact)) {
            node->left = insertNode(node->left, contact);
        }
        else if (contactLess(node->contact, contact)) {
            node->right = insertNode(node->right, contact);
        }

        return node;
    }

    void findMatches(TreeNode* node, string name,
        vector<Contact*>& result) const {
        if (node == nullptr) {
            return;
        }

        string currentName = lowerName(node->contact->name);
        name = lowerName(name);

        if (name < currentName) {
            findMatches(node->left, name, result);
        }
        else if (name > currentName) {
            findMatches(node->right, name, result);
        }
        else {
            findMatches(node->left, name, result);
            result.push_back(node->contact);
            findMatches(node->right, name, result);
        }
    }

    TreeNode* minimumNode(TreeNode* node) {
        while (node->left != nullptr) {
            node = node->left;
        }

        return node;
    }

    TreeNode* deleteNode(TreeNode* node, Contact* contact) {
        if (node == nullptr) {
            return nullptr;
        }

        if (contactLess(contact, node->contact)) {
            node->left = deleteNode(node->left, contact);
        }
        else if (contactLess(node->contact, contact)) {
            node->right = deleteNode(node->right, contact);
        }
        else {
            if (node->left == nullptr) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }

            TreeNode* temp = minimumNode(node->right);
            node->contact = temp->contact;
            node->right = deleteNode(node->right, temp->contact);
        }

        return node;
    }

    void clearTree(TreeNode* node) {
        if (node == nullptr) {
            return;
        }

        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }

public:
    NameBST() {
        root = nullptr;
    }

    void insert(Contact* contact) {
        root = insertNode(root, contact);
    }

    vector<Contact*> searchByName(string name) const {
        vector<Contact*> result;
        findMatches(root, lowerName(name), result);
        return result;
    }

    void remove(Contact* contact) {
        if (contact != nullptr) {
            root = deleteNode(root, contact);
        }
    }

    ~NameBST() {
        clearTree(root);
    }

    NameBST(const NameBST&) = delete;
    NameBST& operator=(const NameBST&) = delete;
};
// ==================== BONUS: RECENTLY VIEWED ====================

struct RecentNode {
    Contact* contact;
    RecentNode* prev;
    RecentNode* next;

    RecentNode(Contact* c) {
        contact = c;
        prev = nullptr;
        next = nullptr;
    }
};

class RecentlyViewed {
private:
    RecentNode* head;
    RecentNode* tail;
    int count;

    void removeNode(RecentNode* node) {
        if (node == nullptr) {
            return;
        }

        if (node == head) {
            head = node->next;
        }
        else {
            node->prev->next = node->next;
        }

        if (node == tail) {
            tail = node->prev;
        }
        else {
            node->next->prev = node->prev;
        }

        delete node;
        count--;
    }

public:
    RecentlyViewed() {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    void addViewed(Contact* contact) {
        if (contact == nullptr) {
            return;
        }

        // If the contact is already in the list, move it to the end.
        RecentNode* current = head;

        while (current != nullptr) {
            if (current->contact == contact) {
                removeNode(current);
                break;
            }

            current = current->next;
        }

        RecentNode* newNode = new RecentNode(contact);

        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }

        count++;

        // Keep only the last 5 viewed contacts.
        if (count > 5) {
            removeNode(head);
        }
    }

    void removeViewed(Contact* contact) {
        RecentNode* current = head;

        while (current != nullptr) {
            RecentNode* nextNode = current->next;

            if (current->contact == contact) {
                removeNode(current);
                return;
            }

            current = nextNode;
        }
    }

    void display() {
        if (head == nullptr) {
            cout << "Recently Viewed list is empty.\n";
            return;
        }

        cout << "\n=== Recently Viewed (Oldest to Newest) ===\n";

        RecentNode* current = head;

        while (current != nullptr) {
            cout << current->contact->name << " | "
                << current->contact->phone << " | "
                << current->contact->email << "\n";

            current = current->next;
        }
    }

    ~RecentlyViewed() {
        RecentNode* current = head;

        while (current != nullptr) {
            RecentNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    RecentlyViewed(const RecentlyViewed&) = delete;
    RecentlyViewed& operator=(const RecentlyViewed&) = delete;
};

// ==================== BONUS: UNDO ====================

struct UndoAction {
    string action;
    string name;
    string phone;
    string email;
};

// ==================== PERSON 4: CONTACT MANAGER ====================
// This class connects the three data structures.
class ContactManager {
private:
    ContactList contactList;
    PhoneTable phoneTable;
    NameBST nameTree;
    RecentlyViewed recentlyViewed;
    stack<UndoAction> undoStack;

    // These two functions are used by Undo.
    bool addContactWithoutUndo(string name, string phone, string email) {
        if (name.empty() || phone.empty()) {
            return false;
        }

        if (phoneTable.search(phone) != nullptr) {
            return false;
        }

        Contact* contact = new Contact(name, phone, email);

        if (!phoneTable.add(contact)) {
            delete contact;
            return false;
        }

        contactList.addContact(contact);
        nameTree.insert(contact);

        return true;
    }

    bool deleteContactWithoutUndo(string phone) {
        Contact* contact = phoneTable.search(phone);

        if (contact == nullptr) {
            return false;
        }

        recentlyViewed.removeViewed(contact);
        phoneTable.remove(phone);
        nameTree.remove(contact);
        contactList.deleteContact(contact);
        delete contact;

        return true;
    }

public:
    ContactManager() {}
    // Add a new contact to all three data structures.
    bool addContact(string name, string phone, string email) {
        if (!addContactWithoutUndo(name, phone, email)) {
            return false;
        }

        UndoAction action;
        action.action = "ADD";
        action.name = name;
        action.phone = phone;
        action.email = email;

        undoStack.push(action);
        return true;
    }

    Contact* searchByPhone(string phone) {
        Contact* contact = phoneTable.search(phone);

        if (contact != nullptr) {
            recentlyViewed.addViewed(contact);
        }

        return contact;
    }

    vector<Contact*> searchByName(string name) {
        vector<Contact*> result = nameTree.searchByName(name);

        for (int i = 0; i < (int)result.size(); i++) {
            recentlyViewed.addViewed(result[i]);
        }

        return result;
    }

    bool updateContact(string oldPhone, string newName,
        string newPhone, string newEmail) {

        Contact* contact = phoneTable.search(oldPhone);

        if (contact == nullptr || newName.empty() || newPhone.empty()) {
            return false;
        }

        // Do not allow using another contact's phone number.
        Contact* phoneCheck = phoneTable.search(newPhone);

        if (phoneCheck != nullptr && phoneCheck != contact) {
            return false;
        }

        phoneTable.remove(oldPhone);
        nameTree.remove(contact);
        contactList.deleteContact(contact);

        contact->name = newName;
        contact->phone = newPhone;
        contact->email = newEmail;

        phoneTable.add(contact);
        nameTree.insert(contact);
        contactList.addContact(contact);

        return true;
    }

    // Delete a contact from all three structures.
    bool deleteContact(string phone) {
        Contact* contact = phoneTable.search(phone);

        if (contact == nullptr) {
            return false;
        }

        UndoAction action;
        action.action = "DELETE";
        action.name = contact->name;
        action.phone = contact->phone;
        action.email = contact->email;

        if (!deleteContactWithoutUndo(phone)) {
            return false;
        }

        undoStack.push(action);
        return true;
    }

    bool undoLastAction() {
        if (undoStack.empty()) {
            return false;
        }

        UndoAction action = undoStack.top();
        undoStack.pop();

        if (action.action == "ADD") {
            return deleteContactWithoutUndo(action.phone);
        }
        else if (action.action == "DELETE") {
            return addContactWithoutUndo(
                action.name, action.phone, action.email);
        }

        return false;
    }

    void displayRecentlyViewed() {
        recentlyViewed.display();
    }
    vector<Contact*> getAllContacts() {
        return contactList.getAllContacts();
    }
    void displayAll() {
        contactList.displayAll();
    }

    // The manager must not be copied because it owns dynamic Contact objects.
    ContactManager(const ContactManager&) = delete;
    ContactManager& operator=(const ContactManager&) = delete;
};
// ==================== PERSON 5: FILE HANDLING ====================
class FileHandler {
public:
    static bool saveToFile(ContactManager& manager, string filename) {
        ofstream file(filename.c_str());

        if (!file.is_open()) {
            return false;
        }

        vector<Contact*> contacts = manager.getAllContacts();

        for (int i = 0; i < (int)contacts.size(); i++) {
            file << contacts[i]->name << "|"
                << contacts[i]->phone << "|"
                << contacts[i]->email << "\n";
        }

        file.close();
        return !file.fail();
    }

    static int loadFromFile(ContactManager& manager, string filename) {
        ifstream file(filename.c_str());

        if (!file.is_open()) {
            return 0;
        }

        int loaded = 0;
        string line;

        while (getline(file, line)) {
            int first = (int)line.find('|');
            int second = (int)line.find('|', first + 1);

            if (first == -1 || second == -1) {
                continue;
            }

            string name = line.substr(0, first);
            string phone = line.substr(first + 1, second - first - 1);
            string email = line.substr(second + 1);

            if (manager.addContact(name, phone, email)) {
                loaded++;
            }
        }

        file.close();
        return loaded;
    }
};
// ==================== MAIN MENU ====================
void showContact(Contact* contact) {
    if (contact == nullptr) {
        return;
    }

    cout << "Name: " << contact->name << "\n";
    cout << "Phone: " << contact->phone << "\n";
    cout << "Email: " << contact->email << "\n";
}

int main() {
    ContactManager manager;

    int loaded = FileHandler::loadFromFile(manager, "contacts.txt");

    if (loaded > 0) {
        cout << loaded << " contact(s) loaded from file.\n";
    }

    while (true) {
        cout << "\n1. Add Contact\n";
        cout << "2. Search by Phone\n";
        cout << "3. Search by Name\n";
        cout << "4. Update Contact\n";
        cout << "5. Delete Contact\n";
        cout << "6. Display All (A-Z)\n";
        cout << "7. Recently Viewed\n";
        cout << "8. Undo Last Action\n";
        cout << "9. Exit\n";

        int choice;
        cout << "Choice: ";
        cin >> choice;
        cin.ignore(10000, '\n');

        if (choice == 1) {
            string name, phone, email;

            cout << "Enter Name: ";
            getline(cin, name);

            cout << "Enter Phone: ";
            getline(cin, phone);

            cout << "Enter Email: ";
            getline(cin, email);

            if (manager.addContact(name, phone, email)) {
                cout << "[Success] Contact added.\n";
            }
            else {
                cout << "[Error] Invalid data or phone number already exists.\n";
            }
        }
        else if (choice == 2) {
            string phone;

            cout << "Enter Phone: ";
            getline(cin, phone);

            Contact* contact = manager.searchByPhone(phone);

            if (contact != nullptr) {
                cout << "Contact Found:\n";
                showContact(contact);
            }
            else {
                cout << "[Not Found] Contact does not exist.\n";
            }
        }
        else if (choice == 3) {
            string name;

            cout << "Enter Name: ";
            getline(cin, name);

            vector<Contact*> result = manager.searchByName(name);

            if (result.empty()) {
                cout << "[Not Found] No contact with this name.\n";
            }
            else {
                cout << "--- Search Results ---\n";

                for (int i = 0; i < (int)result.size(); i++) {
                    showContact(result[i]);
                    cout << "----------------------\n";
                }
            }
        }
        else if (choice == 4) {
            string oldPhone, newName, newPhone, newEmail;

            cout << "Enter the current phone number: ";
            getline(cin, oldPhone);

            cout << "Enter the new name: ";
            getline(cin, newName);

            cout << "Enter the new phone number: ";
            getline(cin, newPhone);

            cout << "Enter the new email: ";
            getline(cin, newEmail);

            if (manager.updateContact(oldPhone, newName, newPhone, newEmail)) {
                cout << "[Success] Contact updated.\n";
            }
            else {
                cout << "[Error] Contact not found or phone already exists.\n";
            }
        }
        else if (choice == 5) {
            string phone;

            cout << "Enter Phone to Delete: ";
            getline(cin, phone);

            if (manager.deleteContact(phone)) {
                cout << "[Deleted] Contact removed.\n";
            }
            else {
                cout << "[Error] Contact not found.\n";
            }
        }
        else if (choice == 6) {
            manager.displayAll();
        }
        else if (choice == 7) {
            manager.displayRecentlyViewed();
        }
        else if (choice == 8) {
            if (manager.undoLastAction()) {
                cout << "[Success] Last ADD/DELETE action was undone.\n";
            }
            else {
                cout << "[Error] There is no action to undo.\n";
            }
        }
        else if (choice == 9) {
            if (FileHandler::saveToFile(manager, "contacts.txt")) {
                cout << "Contacts saved successfully.\n";
            }
            else {
                cout << "Could not save contacts.\n";
            }

            cout << "Goodbye!\n";
            break;
        }
        else {
            cout << "[Error] Invalid choice. Enter a number from 1 to 9.\n";
        }
    }

    return 0;
}