#include <iostream>
#include <string>
#include <vector>
#include <utility>
using namespace std;

// Support from person 1, included only to make this file runnable by itself.
string lowerName(string name) {
    for (char& c : name) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return name;
}

struct Contact_GX {
    string name, phone, email;
    Contact_GX* prev;
    Contact_GX* next;

    Contact_GX(string n, string p, string e)
        : name(n), phone(p), email(e), prev(nullptr), next(nullptr) {}
};

// Phone is a tie-breaker when two names are equal.
bool contactLess(const Contact_GX* a, const Contact_GX* b) {
    string first = lowerName(a->name);
    string second = lowerName(b->name);
    if (first != second) return first < second;
    return a->phone < b->phone;
}

// ==================== PERSON 3: BINARY SEARCH TREE ====================
struct TreeNode_GX {
    Contact_GX* contact;
    TreeNode_GX* left;
    TreeNode_GX* right;

    explicit TreeNode_GX(Contact_GX* c) : contact(c), left(nullptr), right(nullptr) {}
};

class NameBST_GX {
private:
    TreeNode_GX* root;

    TreeNode_GX* insertNode(TreeNode_GX* node, Contact_GX* contact) {
        if (node == nullptr) return new TreeNode_GX(contact);
        if (contactLess(contact, node->contact)) {
            node->left = insertNode(node->left, contact);
        } else if (contactLess(node->contact, contact)) {
            node->right = insertNode(node->right, contact);
        }
        return node;
    }

    void findMatches(TreeNode_GX* node, const string& name,
                     vector<Contact_GX*>& result) const {
        if (node == nullptr) return;
        string currentName = lowerName(node->contact->name);
        if (name < currentName) {
            findMatches(node->left, name, result);
        } else if (name > currentName) {
            findMatches(node->right, name, result);
        } else {
            // Equal names can be in both subtrees because phone breaks ties.
            findMatches(node->left, name, result);
            result.push_back(node->contact);
            findMatches(node->right, name, result);
        }
    }

    TreeNode_GX* minimumNode(TreeNode_GX* node) const {
        while (node->left != nullptr) node = node->left;
        return node;
    }

    TreeNode_GX* deleteNode(TreeNode_GX* node, const Contact_GX* contact) {
        if (node == nullptr) return nullptr;
        if (contactLess(contact, node->contact)) {
            node->left = deleteNode(node->left, contact);
        } else if (contactLess(node->contact, contact)) {
            node->right = deleteNode(node->right, contact);
        } else {
            if (node->left == nullptr || node->right == nullptr) {
                TreeNode_GX* child = node->left != nullptr ? node->left : node->right;
                delete node;
                return child;
            }
            // Replace only the index pointer, never copy/delete the Contact itself.
            TreeNode_GX* successor = minimumNode(node->right);
            node->contact = successor->contact;
            node->right = deleteNode(node->right, successor->contact);
        }
        return node;
    }

    void clearNodes(TreeNode_GX* node) {
        if (node == nullptr) return;
        clearNodes(node->left);
        clearNodes(node->right);
        delete node;
    }

public:
    NameBST_GX() : root(nullptr) {}
    NameBST_GX(const NameBST_GX&) = delete;
    NameBST_GX& operator=(const NameBST_GX&) = delete;
    ~NameBST_GX() { clearNodes(root); }

    void insert(Contact_GX* contact) { root = insertNode(root, contact); }

    vector<Contact_GX*> searchByName(const string& name) const {
        vector<Contact_GX*> result;
        findMatches(root, lowerName(name), result);
        return result;
    }

    void remove(Contact_GX* contact) { root = deleteNode(root, contact); }

    void swapWith(NameBST_GX& other) { swap(root, other.root); }
};


// Small demo only. ContactManager owns the contacts in the full project.
int main() {
    Contact_GX first("Omar", "030", "omar1@example.com");
    Contact_GX second("Ali", "010", "ali@example.com");
    Contact_GX third("Ziad", "050", "ziad@example.com");
    Contact_GX fourth("omar", "020", "omar2@example.com");
    Contact_GX fifth("Omar", "040", "omar3@example.com");
    NameBST_GX tree;
    for (Contact_GX* c : {&first, &second, &third, &fourth, &fifth}) tree.insert(c);
    cout << "Search for OMAR (3 matches):\n";
    for (Contact_GX* c : tree.searchByName("OMAR")) {
        cout << c->name << " | " << c->phone << " | " << c->email << '\n';
    }
    tree.remove(&first);
    cout << "\nAfter deleting Omar, phone 030 (2 matches):\n";
    for (Contact_GX* c : tree.searchByName("omar")) {
        cout << c->name << " | " << c->phone << '\n';
    }
    return 0;
}
