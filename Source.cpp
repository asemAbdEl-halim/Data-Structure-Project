#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <cctype>
using namespace std;

// Convert name to lowercase for case-insensitive comparison.
string lowerName(string name) {
    for (int i = 0; i < (int)name.length(); i++) {
        name[i] = (char)tolower((unsigned char)name[i]);
    }
    return name;
}

// ==================== PERSON 1: CONTACT ====================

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

bool contactLess(Contact_GX* first, Contact_GX* second) {
    string name1 = lowerName(first->name);
    string name2 = lowerName(second->name);

    if (name1 != name2) {
        return name1 < name2;
    }

    return first->phone < second->phone;
}

// ==================== PERSON 1: DOUBLY LINKED LIST ====================

class ContactList_GX {
private:
    Contact_GX* head;
    Contact_GX* tail;

public:
    ContactList_GX() {
        head = nullptr;
        tail = nullptr;
    }

    void addContact(Contact_GX* contact) {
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

        Contact_GX* current = head;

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
    void deleteContact(Contact_GX* contact) {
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

        Contact_GX* current = head;

        cout << "\n=== All Contacts (A-Z) ===\n";

        while (current != nullptr) {
            cout << current->name << " | "
                << current->phone << " | "
                << current->email << "\n";

            current = current->next;
        }

        cout << "==========================\n";
    }

    vector<Contact_GX*> getAllContacts() {
        vector<Contact_GX*> contacts;
        Contact_GX* current = head;

        while (current != nullptr) {
            contacts.push_back(current);
            current = current->next;
        }

        return contacts;
    }

    // This list owns the Contact objects.
    ~ContactList_GX() {
        Contact_GX* current = head;

        while (current != nullptr) {
            Contact_GX* nextContact = current->next;
            delete current;
            current = nextContact;
        }
    }

    ContactList_GX(const ContactList_GX&) = delete;
    ContactList_GX& operator=(const ContactList_GX&) = delete;
};

// ==================== PERSON 2: HASH TABLE ====================

class PhoneTable_GX {
private:
    unordered_map<string, Contact_GX*> table;

public:
    Contact_GX* search(const string& phone) const {
        auto it = table.find(phone);

        if (it != table.end()) {
            return it->second;
        }

        return nullptr;
    }

    bool add(Contact_GX* contact) {
        if (contact == nullptr) {
            return false;
        }

        return table.emplace(contact->phone, contact).second;
    }

    Contact_GX* remove(const string& phone) {
        auto it = table.find(phone);

        if (it == table.end()) {
            return nullptr;
        }

        Contact_GX* contact = it->second;
        table.erase(it);

        return contact;
    }
};

// ==================== PERSON 3: BINARY SEARCH TREE ====================

struct TreeNode_GX {
    Contact_GX* contact;
    TreeNode_GX* left;
    TreeNode_GX* right;

    TreeNode_GX(Contact_GX* c) {
        contact = c;
        left = nullptr;
        right = nullptr;
    }
};

class NameBST_GX {
private:
    TreeNode_GX* root;

    TreeNode_GX* insertNode(TreeNode_GX* node, Contact_GX* contact) {
        if (node == nullptr) {
            return new TreeNode_GX(contact);
        }

        if (contactLess(contact, node->contact)) {
            node->left = insertNode(node->left, contact);
        }
        else if (contactLess(node->contact, contact)) {
            node->right = insertNode(node->right, contact);
        }

        return node;
    }

    void findMatches(TreeNode_GX* node, string name,
        vector<Contact_GX*>& result) const {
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

    TreeNode_GX* minimumNode(TreeNode_GX* node) {
        while (node->left != nullptr) {
            node = node->left;
        }

        return node;
    }

    TreeNode_GX* deleteNode(TreeNode_GX* node, Contact_GX* contact) {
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
                TreeNode_GX* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr) {
                TreeNode_GX* temp = node->left;
                delete node;
                return temp;
            }

            TreeNode_GX* temp = minimumNode(node->right);
            node->contact = temp->contact;
            node->right = deleteNode(node->right, temp->contact);
        }

        return node;
    }

    void clearTree(TreeNode_GX* node) {
        if (node == nullptr) {
            return;
        }

        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }

public:
    NameBST_GX() {
        root = nullptr;
    }

    void insert(Contact_GX* contact) {
        root = insertNode(root, contact);
    }

    vector<Contact_GX*> searchByName(string name) const {
        vector<Contact_GX*> result;
        findMatches(root, lowerName(name), result);
        return result;
    }

    void remove(Contact_GX* contact) {
        if (contact != nullptr) {
            root = deleteNode(root, contact);
        }
    }

    ~NameBST_GX() {
        clearTree(root);
    }

    NameBST_GX(const NameBST_GX&) = delete;
    NameBST_GX& operator=(const NameBST_GX&) = delete;
};

// ==================== TEMPORARY PERSON 4 CONNECTION ====================
// This class connects the three data structures until Person 4 finishes
// the final ContactManager class.

class ContactManager_GX {
private:
    // The list is the only structure that deletes Contact objects.
    // Other structures store pointers to the same Contact objects.
    ContactList_GX contactList;
    PhoneTable_GX phoneTable;
    NameBST_GX nameTree;

public:
    bool addContact(string name, string phone, string email) {
        if (name.empty() || phone.empty()) {
            return false;
        }

        if (phoneTable.search(phone) != nullptr) {
            return false;
        }

        Contact_GX* contact = new Contact_GX(name, phone, email);

        phoneTable.add(contact);
        contactList.addContact(contact);
        nameTree.insert(contact);

        return true;
    }

    Contact_GX* searchByPhone(string phone) const {
        return phoneTable.search(phone);
    }

    vector<Contact_GX*> searchByName(string name) const {
        return nameTree.searchByName(name);
    }

    bool deleteContact(string phone) {
        Contact_GX* contact = phoneTable.search(phone);

        if (contact == nullptr) {
            return false;
        }

        phoneTable.remove(phone);
        nameTree.remove(contact);
        contactList.deleteContact(contact);

        // The Contact object is deleted here, after removing it from
        // all structures. The list will no longer delete this object.
        delete contact;

        return true;
    }

    bool updateContact(string oldPhone, string newName,
        string newPhone, string newEmail) {
        Contact_GX* contact = phoneTable.search(oldPhone);

        if (contact == nullptr || newName.empty() || newPhone.empty()) {
            return false;
        }

        Contact_GX* phoneCheck = phoneTable.search(newPhone);

        if (phoneCheck != nullptr && phoneCheck != contact) {
            return false;
        }

        // Remove the old pointer from all indexes before changing its key.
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

    vector<Contact_GX*> getAllContacts() {
        return contactList.getAllContacts();
    }

    void displayAll() {
        contactList.displayAll();
    }
};

// ==================== PERSON 5: FILE HANDLING ====================

class FileHandler_GX {
public:
    static bool saveToFile(ContactManager_GX& manager, string filename) {
        ofstream file(filename.c_str());

        if (!file.is_open()) {
            return false;
        }

        vector<Contact_GX*> contacts = manager.getAllContacts();

        for (int i = 0; i < (int)contacts.size(); i++) {
            file << contacts[i]->name << "|"
                << contacts[i]->phone << "|"
                << contacts[i]->email << "\n";
        }

        file.close();
        return !file.fail();
    }

    static int loadFromFile(ContactManager_GX& manager, string filename) {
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

void showContact(Contact_GX* contact) {
    if (contact == nullptr) {
        return;
    }

    cout << "Name: " << contact->name << "\n";
    cout << "Phone: " << contact->phone << "\n";
    cout << "Email: " << contact->email << "\n";
}

int main() {
    ContactManager_GX manager;

    int loaded = FileHandler_GX::loadFromFile(manager, "contacts.txt");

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
        cout << "7. Exit\n";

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

            Contact_GX* contact = manager.searchByPhone(phone);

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

            vector<Contact_GX*> result = manager.searchByName(name);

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
            if (FileHandler_GX::saveToFile(manager, "contacts.txt")) {
                cout << "Contacts saved successfully.\n";
            }
            else {
                cout << "Could not save contacts.\n";
            }

            cout << "Goodbye!\n";
            break;
        }
        else {
            cout << "[Error] Invalid choice. Enter a number from 1 to 7.\n";
        }
    }

    return 0;
}
