// =====================================================================
// MemberList.cpp  -  تنفيذ الـ Singly Linked List
// =====================================================================
#include "MemberList.h"
#include <iostream>
#include <cctype>

MemberList::MemberList() : head(nullptr), tail(nullptr), count(0) {}

MemberList::~MemberList() {
    clear();
}

// بنمشي node node ونمسحها. لازم نحفظ next قبل الـ delete
// عشان بعد الـ delete مينفعش نلمس الـ node (dangling pointer).
void MemberList::clear() {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = tail = nullptr;
    count = 0;
}

// الإضافة في الآخر: عندنا tail فمش محتاجين نلف على الـ List كلها → O(1)
Member* MemberList::insertBack(const Member& member) {
    Node* node = new Node(member);
    if (head == nullptr) {          // الحالة الفاضية: العنصر ده أول وآخر عنصر
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    ++count;
    return &node->data;             // عنوان العضو جوه الـ node (للـ BST)
}

// الحذف: بنمسك pointer على اللي قبله (previous) عشان نربطه باللي بعده.
// الحالات: List فاضية / العنصر هو الـ head / في النص / هو الـ tail.
bool MemberList::removeById(int id) {
    Node* previous = nullptr;
    Node* current  = head;

    while (current != nullptr && current->data.id != id) {
        previous = current;
        current  = current->next;
    }
    if (current == nullptr) {
        return false;               // مش موجود (أو الـ List فاضية)
    }

    if (previous == nullptr) {      // بنمسح الـ head
        head = current->next;
    } else {
        previous->next = current->next;
    }
    if (current == tail) {          // لو مسحنا آخر عنصر، الـ tail يرجع للي قبله
        tail = previous;
    }
    delete current;
    --count;
    return true;
}

Member* MemberList::findById(int id) {
    for (Node* current = head; current != nullptr; current = current->next) {
        if (current->data.id == id) {
            return &current->data;
        }
    }
    return nullptr;
}

const Member* MemberList::findById(int id) const {
    for (const Node* current = head; current != nullptr; current = current->next) {
        if (current->data.id == id) {
            return &current->data;
        }
    }
    return nullptr;
}

// دالة مساعدة: تحويل نص لـ lowercase عشان البحث ميفرقش بين A و a.
static std::string toLowerCopy(const std::string& text) {
    std::string result = text;
    for (std::string::size_type i = 0; i < result.size(); ++i) {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

int MemberList::searchByName(const std::string& text) const {
    const std::string key = toLowerCopy(text);
    int found = 0;
    for (const Node* current = head; current != nullptr; current = current->next) {
        if (toLowerCopy(current->data.name).find(key) != std::string::npos) {
            if (found == 0) {
                printMemberTableHeader();
            }
            printMemberRow(current->data);
            ++found;
        }
    }
    return found;
}

void MemberList::display() const {
    if (head == nullptr) {
        std::cout << "  (No members stored.)\n";
        return;
    }
    printMemberTableHeader();
    for (const Node* current = head; current != nullptr; current = current->next) {
        printMemberRow(current->data);
    }
}

int MemberList::copyPointersTo(const Member** array, int capacity) const {
    int index = 0;
    for (const Node* current = head; current != nullptr && index < capacity;
         current = current->next) {
        array[index++] = &current->data;
    }
    return index;
}
