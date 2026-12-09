#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
using namespace std;

struct Member {
    int id;
    string name, club, role, status;
};

void printMember(const Member& m) {
    cout << m.id << " | " << m.name << " | " << m.club << " | " << m.role << " | " << m.status << "\n";
}

// ================= Linked List =================
class MemberList {
    struct Node { Member data; Node* next; };
    Node* head = nullptr;
    int count = 0;
public:
    ~MemberList() {
        while (head) { Node* t = head; head = head->next; delete t; }
    }
    Member* insert(const Member& m) {
        head = new Node{m, head};
        count++;
        return &head->data;
    }
    bool remove(int id) {
        Node* prev = nullptr;
        Node* cur = head;
        while (cur && cur->data.id != id) { prev = cur; cur = cur->next; }
        if (!cur) return false;
        if (prev) prev->next = cur->next;
        else head = cur->next;
        delete cur;
        count--;
        return true;
    }
    Member* search(int id) {
        for (Node* cur = head; cur; cur = cur->next)
            if (cur->data.id == id) return &cur->data;
        return nullptr;
    }
    void display() {
        if (!head) cout << "No members.\n";
        for (Node* cur = head; cur; cur = cur->next) printMember(cur->data);
    }
    int toArray(Member* arr[]) {
        int i = 0;
        for (Node* cur = head; cur; cur = cur->next) arr[i++] = &cur->data;
        return i;
    }
    int size() { return count; }
};

// ================= BST =================
class MemberBST {
    struct Node { Member* m; Node* left; Node* right; };
    Node* root = nullptr;

    bool insert(Node*& n, Member* m) {
        if (!n) { n = new Node{m, nullptr, nullptr}; return true; }
        if (m->id < n->m->id) return insert(n->left, m);
        if (m->id > n->m->id) return insert(n->right, m);
        return false;
    }
    Node* remove(Node* n, int id) {
        if (!n) return nullptr;
        if (id < n->m->id) n->left = remove(n->left, id);
        else if (id > n->m->id) n->right = remove(n->right, id);
        else {
            if (!n->left || !n->right) {
                Node* child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
            Node* s = n->right;
            while (s->left) s = s->left;
            n->m = s->m;
            n->right = remove(n->right, s->m->id);
        }
        return n;
    }
    void inorder(Node* n) {
        if (!n) return;
        inorder(n->left);
        cout << n->m->id << " ";
        inorder(n->right);
    }
    void preorder(Node* n) {
        if (!n) return;
        cout << n->m->id << " ";
        preorder(n->left);
        preorder(n->right);
    }
    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
public:
    ~MemberBST() { destroy(root); }
    bool insert(Member* m) { return insert(root, m); }
    void remove(int id) { root = remove(root, id); }
    Member* search(int id) {
        Node* n = root;
        while (n && n->m->id != id) n = (id < n->m->id) ? n->left : n->right;
        return n ? n->m : nullptr;
    }
    void display() {
        cout << "Inorder:  "; inorder(root);
        cout << "\nPreorder: "; preorder(root);
        cout << "\n";
    }
};

// ================= Queue (circular array) =================
const int CAPACITY = 5;

class ApplicationQueue {
    Member items[CAPACITY];
    int frontIdx = 0, count = 0;
public:
    bool enqueue(const Member& m) {
        if (isFull()) return false;
        items[(frontIdx + count) % CAPACITY] = m;
        count++;
        return true;
    }
    bool dequeue() {
        if (isEmpty()) return false;
        frontIdx = (frontIdx + 1) % CAPACITY;
        count--;
        return true;
    }
    Member front() { return items[frontIdx]; }
    bool isEmpty() { return count == 0; }
    bool isFull() { return count == CAPACITY; }
    int size() { return count; }
    void display() {
        if (isEmpty()) cout << "No pending applications.\n";
        for (int i = 0; i < count; i++) printMember(items[(frontIdx + i) % CAPACITY]);
    }
};

// ================= Stack (linked) =================
enum ActionType { ADD, REMOVE, UPDATE };

struct Action {
    ActionType type;
    Member before;
};

class ActionStack {
    struct Node { Action data; Node* next; };
    Node* top = nullptr;
    int count = 0;
public:
    ~ActionStack() {
        while (top) { Node* t = top; top = top->next; delete t; }
    }
    void push(const Action& a) {
        top = new Node{a, top};
        count++;
    }
    Action pop() {
        Action a = top->data;
        Node* t = top;
        top = top->next;
        delete t;
        count--;
        return a;
    }
    Action peek() { return top->data; }
    bool isEmpty() { return top == nullptr; }
    int size() { return count; }
    void display() {
        if (isEmpty()) cout << "No changes.\n";
        const string names[] = {"ADD", "REMOVE", "UPDATE"};
        for (Node* n = top; n; n = n->next)
            cout << names[n->data.type] << " member " << n->data.before.id << "\n";
    }
};

// ================= Insertion Sort =================
void insertionSort(Member* arr[], int n) {
    for (int i = 1; i < n; i++) {
        Member* key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j]->name > key->name) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// ================= Integration =================
MemberList memberList;
MemberBST memberTree;
ApplicationQueue appQueue;
ActionStack history;

void addMember(const Member& m) {
    memberTree.insert(memberList.insert(m));
}

void removeMember(int id) {
    memberTree.remove(id);
    memberList.remove(id);
}

void undo() {
    if (history.isEmpty()) { cout << "Nothing to undo.\n"; return; }
    Action a = history.pop();
    if (a.type == ADD) removeMember(a.before.id);
    else if (a.type == REMOVE) addMember(a.before);
    else *memberTree.search(a.before.id) = a.before;
    cout << "Last change undone.\n";
}

// ================= Input =================
int readInt(const string& prompt, int minV, int maxV) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) exit(0);
        stringstream ss(line);
        int v;
        char extra;
        if (ss >> v && !(ss >> extra) && v >= minV && v <= maxV) return v;
        cout << "Invalid input (" << minV << "-" << maxV << ").\n";
    }
}

string readText(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) exit(0);
        if (!line.empty()) return line;
        cout << "This field cannot be empty.\n";
    }
}

int readId() { return readInt("ID: ", 1, 999999999); }

string readRole() {
    const string roles[] = {"Member", "Officer", "President"};
    return roles[readInt("Role (1=Member, 2=Officer, 3=President): ", 1, 3) - 1];
}

// ================= Main =================
int main() {
    while (true) {
        cout << "\n=== Campus Club Membership Manager ===\n"
             << "1. Add member\n2. Remove member\n3. Search by ID (BST)\n"
             << "4. Update role / status\n5. Show members (Linked List)\n"
             << "6. Show BST traversals\n7. Show sorted by name (Insertion Sort)\n"
             << "8. Submit application (Queue)\n9. Show applications\n"
             << "10. Process next application\n11. Show recent changes (Stack)\n"
             << "12. Undo last change\n0. Exit\n";
        int choice = readInt("Choice: ", 0, 12);

        if (choice == 0) break;

        if (choice == 1 || choice == 8) {
            Member m;
            m.id = readId();
            if (memberTree.search(m.id)) { cout << "Error: duplicate ID.\n"; continue; }
            if (choice == 8 && appQueue.isFull()) { cout << "Error: queue is full.\n"; continue; }
            m.name = readText("Name: ");
            m.club = readText("Club: ");
            m.status = "Active";
            if (choice == 1) {
                m.role = readRole();
                addMember(m);
                history.push({ADD, m});
                cout << "Member added.\n";
            } else {
                m.role = "Member";
                appQueue.enqueue(m);
                cout << "Application added. Pending: " << appQueue.size() << "\n";
            }
        } else if (choice == 2) {
            Member* m = memberTree.search(readId());
            if (!m) { cout << "Not found.\n"; continue; }
            history.push({REMOVE, *m});
            removeMember(m->id);
            cout << "Member removed.\n";
        } else if (choice == 3) {
            Member* m = memberTree.search(readId());
            if (m) printMember(*m);
            else cout << "Not found.\n";
        } else if (choice == 4) {
            Member* m = memberTree.search(readId());
            if (!m) { cout << "Not found.\n"; continue; }
            history.push({UPDATE, *m});
            m->role = readRole();
            m->status = readInt("Status (1=Active, 2=Suspended): ", 1, 2) == 1 ? "Active" : "Suspended";
            cout << "Member updated.\n";
        } else if (choice == 5) {
            memberList.display();
            cout << "Total: " << memberList.size() << "\n";
        } else if (choice == 6) {
            memberTree.display();
        } else if (choice == 7) {
            int n = memberList.size();
            Member** arr = new Member*[n];
            memberList.toArray(arr);
            insertionSort(arr, n);
            for (int i = 0; i < n; i++) printMember(*arr[i]);
            if (n == 0) cout << "No members.\n";
            delete[] arr;
        } else if (choice == 9) {
            appQueue.display();
        } else if (choice == 10) {
            if (appQueue.isEmpty()) { cout << "No pending applications.\n"; continue; }
            Member m = appQueue.front();
            printMember(m);
            if (readInt("1=Approve, 2=Reject: ", 1, 2) == 2) {
                appQueue.dequeue();
                cout << "Rejected.\n";
            } else if (memberTree.search(m.id)) {
                cout << "Cannot approve: duplicate ID. Application stays in queue.\n";
            } else {
                addMember(m);
                history.push({ADD, m});
                appQueue.dequeue();
                cout << "Approved.\n";
            }
        } else if (choice == 11) {
            history.display();
        } else if (choice == 12) {
            undo();
        }
    }
    cout << "Goodbye.\n";
    return 0;
}
