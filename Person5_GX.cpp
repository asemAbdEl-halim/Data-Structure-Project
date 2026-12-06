// Person5_GX.cpp -- Person 5: File Handling + Main Menu (single file)
//
// Testing now (with built-in stub, no teammate code needed):
//     g++ -std=c++11 -Wall -Wextra -DUSE_STUB Person5_GX.cpp -o app
// Real project: compile WITHOUT -DUSE_STUB; it includes "ContactManager_GX.h"
// (Person 4) which must provide: Contact_GX{name,phone,email} and
// ContactManager_GX { addContact, searchByPhone, searchByName,
//                     deleteContact, getAllContacts }.
// Remember: replace "GX" with your group number in all class names.

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

// ======================================================================
// Real manager  OR  testing stub
// ======================================================================
#ifdef USE_STUB
#include <algorithm>
#include <cctype>

// ---- STUB: for testing only. Not part of the submission. ----
struct Contact_GX {
    std::string name, phone, email;
};

class ContactManager_GX {
    std::vector<Contact_GX*> list;   // kept sorted A-Z

    static std::string low(std::string s) {
        for (size_t i = 0; i < s.size(); ++i) s[i] = (char)std::tolower((unsigned char)s[i]);
        return s;
    }
public:
    ~ContactManager_GX() { for (size_t i = 0; i < list.size(); ++i) delete list[i]; }

    bool addContact(const std::string& n, const std::string& p, const std::string& e) {
        if (searchByPhone(p)) return false;
        Contact_GX* c = new Contact_GX{n, p, e};
        size_t i = 0;
        while (i < list.size() && low(list[i]->name) <= low(n)) ++i;
        list.insert(list.begin() + i, c);
        return true;
    }
    Contact_GX* searchByPhone(const std::string& p) {
        for (size_t i = 0; i < list.size(); ++i) if (list[i]->phone == p) return list[i];
        return nullptr;
    }
    std::vector<Contact_GX*> searchByName(const std::string& n) {
        std::vector<Contact_GX*> r;
        for (size_t i = 0; i < list.size(); ++i) if (low(list[i]->name) == low(n)) r.push_back(list[i]);
        return r;
    }
    bool deleteContact(const std::string& p) {
        for (size_t i = 0; i < list.size(); ++i)
            if (list[i]->phone == p) { delete list[i]; list.erase(list.begin() + i); return true; }
        return false;
    }
    std::vector<Contact_GX*> getAllContacts() { return list; }
};
// ---- end of STUB ----
#else
#include "ContactManager_GX.h"
#endif

using namespace std;

// ======================================================================
// Shared helper
// ======================================================================
// Removes spaces, tabs and '\r' from both ends (handles Windows line endings).
static string trim(const string& s) {
    const char* ws = " \t\r\n";
    size_t b = s.find_first_not_of(ws);
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

// ======================================================================
// File persistence   (file format: one contact per line -> name|phone|email)
// ======================================================================
class FileHandler_GX {
public:
    // Writes all contacts (A-Z order). Returns false on I/O error.
    static bool saveToFile(ContactManager_GX& manager, const string& filename) {
        ofstream out(filename.c_str());
        if (!out.is_open()) return false;

        vector<Contact_GX*> all = manager.getAllContacts();   // A-Z order
        for (size_t i = 0; i < all.size(); ++i)
            out << all[i]->name << '|' << all[i]->phone << '|' << all[i]->email << '\n';

        out.close();
        return !out.fail();
    }

    // Reads contacts and adds each via manager.addContact(), so all three
    // data structures are rebuilt. Returns number loaded, or -1 if the file
    // cannot be opened. 'skipped' receives the count of bad/duplicate lines.
    static int loadFromFile(ContactManager_GX& manager, const string& filename,
                            int* skipped = nullptr) {
        if (skipped) *skipped = 0;

        ifstream in(filename.c_str());
        if (!in.is_open()) return -1;            // first run: no file yet

        int loaded = 0, bad = 0;
        string line;
        while (getline(in, line)) {
            if (trim(line).empty()) continue;    // ignore blank lines

            size_t p1 = line.find('|');
            size_t p2 = (p1 == string::npos) ? string::npos : line.find('|', p1 + 1);
            if (p1 == string::npos || p2 == string::npos) { ++bad; continue; }

            string name  = trim(line.substr(0, p1));
            string phone = trim(line.substr(p1 + 1, p2 - p1 - 1));
            string email = trim(line.substr(p2 + 1));

            if (name.empty() || phone.empty()) { ++bad; continue; }

            if (manager.addContact(name, phone, email)) ++loaded;
            else ++bad;                          // duplicate phone, etc.
        }

        if (skipped) *skipped = bad;
        return loaded;
    }
};

// ======================================================================
// Main menu
// ======================================================================
static const string DATA_FILE = "contacts.txt";

// Prints prompt, reads a full line. Returns false on end-of-input (Ctrl+D / Ctrl+Z).
static bool readLine(const string& prompt, string& out) {
    cout << prompt;
    if (!getline(cin, out)) return false;
    out = trim(out);
    return true;
}

static void showMenu() {
    cout << "\n1. Add Contact\n"
         << "2. Search by Phone\n"
         << "3. Search by Name\n"
         << "4. Delete Contact\n"
         << "5. Display All (A-Z)\n"
         << "6. Exit\n";
}

// '|' is the file delimiter, so it is not allowed inside fields.
static bool hasDelimiter(const string& s) { return s.find('|') != string::npos; }

static void printContact(const Contact_GX* c) {
    cout << "Name: " << c->name << " | Phone: " << c->phone
         << " | Email: " << c->email << "\n";
}

static void doAdd(ContactManager_GX& mgr) {
    string name, phone, email;
    if (!readLine("Enter Name: ", name)) return;
    if (!readLine("Enter Phone: ", phone)) return;
    if (!readLine("Enter Email: ", email)) return;

    if (name.empty() || phone.empty()) {
        cout << "[Error] Name and phone cannot be empty.\n";
    } else if (hasDelimiter(name) || hasDelimiter(phone) || hasDelimiter(email)) {
        cout << "[Error] The character '|' is not allowed.\n";
    } else if (mgr.addContact(name, phone, email)) {
        cout << "[Success] Contact '" << name << "' added.\n";
    } else {
        cout << "[Error] Phone number already exists.\n";
    }
}

static void doSearchPhone(ContactManager_GX& mgr) {
    string phone;
    if (!readLine("Enter Phone: ", phone)) return;

    Contact_GX* c = mgr.searchByPhone(phone);
    if (c) cout << "Found -> Name: " << c->name << " | Phone: " << c->phone
                << " | Email: " << c->email << "\n";
    else   cout << "[Not Found] No contact with phone: " << phone << "\n";
}

static void doSearchName(ContactManager_GX& mgr) {
    string name;
    if (!readLine("Enter Name: ", name)) return;

    vector<Contact_GX*> res = mgr.searchByName(name);
    if (res.empty()) {
        cout << "[Not Found] No contact with name: " << name << "\n";
        return;
    }
    cout << "--- Match for '" << name << "' ---\n";
    for (size_t i = 0; i < res.size(); ++i) printContact(res[i]);
}

static void doDelete(ContactManager_GX& mgr) {
    string phone;
    if (!readLine("Enter Phone to Delete: ", phone)) return;

    Contact_GX* c = mgr.searchByPhone(phone);
    if (!c) { cout << "[Error] Contact not found.\n"; return; }

    string name = c->name;                    // copy BEFORE the node is deleted
    if (mgr.deleteContact(phone)) cout << "[Deleted] Removed contact '" << name << "'.\n";
    else                          cout << "[Error] Contact not found.\n";
}

static void doDisplayAll(ContactManager_GX& mgr) {
    vector<Contact_GX*> all = mgr.getAllContacts();
    if (all.empty()) { cout << "[Info] No contacts to display.\n"; return; }

    cout << "=== All Contacts (A-Z) ===\n";
    for (size_t i = 0; i < all.size(); ++i)
        cout << all[i]->name << " | " << all[i]->phone << " | " << all[i]->email << "\n";
    cout << "==========================\n";
}

static void saveAndReport(ContactManager_GX& mgr) {
    if (FileHandler_GX::saveToFile(mgr, DATA_FILE))
        cout << "[Info] Contacts saved to " << DATA_FILE << ".\n";
    else
        cout << "[Error] Could not save contacts to " << DATA_FILE << ".\n";
}

int main() {
    ContactManager_GX manager;     // destructor frees all memory when main ends

    int skipped = 0;
    int loaded = FileHandler_GX::loadFromFile(manager, DATA_FILE, &skipped);
    if (loaded > 0)
        cout << "[Info] Loaded " << loaded << " contact(s) from " << DATA_FILE << ".\n";
    if (skipped > 0)
        cout << "[Warning] Skipped " << skipped << " invalid/duplicate line(s).\n";

    while (true) {
        showMenu();
        string line;
        if (!readLine("Choice: ", line)) {          // input closed
            cout << "\n";
            saveAndReport(manager);
            break;
        }

        if (line.size() != 1 || line[0] < '1' || line[0] > '6') {
            cout << "[Error] Invalid choice. Please enter a number from 1 to 6.\n";
            continue;
        }

        switch (line[0]) {
            case '1': doAdd(manager);         break;
            case '2': doSearchPhone(manager); break;
            case '3': doSearchName(manager);  break;
            case '4': doDelete(manager);      break;
            case '5': doDisplayAll(manager);  break;
            case '6':
                saveAndReport(manager);
                cout << "Goodbye!\n";
                return 0;
        }
    }
    return 0;
}
