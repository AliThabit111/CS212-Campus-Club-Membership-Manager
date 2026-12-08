// =====================================================================
// ClubList.cpp  -  نفس فكرة MemberList بالظبط بس على سجلات الأندية
// =====================================================================
#include "ClubList.h"
#include <iostream>
#include <iomanip>

ClubList::ClubList() : head(nullptr), tail(nullptr), count(0) {}

ClubList::~ClubList() {
    clear();
}

void ClubList::clear() {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;   // نحفظ اللي بعده قبل المسح
        delete current;
        current = nextNode;
    }
    head = tail = nullptr;
    count = 0;
}

void ClubList::insertBack(const Club& club) {
    Node* node = new Node(club);
    if (head == nullptr) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    ++count;
}

bool ClubList::removeById(int id) {
    Node* previous = nullptr;
    Node* current  = head;
    while (current != nullptr && current->data.id != id) {
        previous = current;
        current  = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    if (previous == nullptr) {
        head = current->next;
    } else {
        previous->next = current->next;
    }
    if (current == tail) {
        tail = previous;
    }
    delete current;
    --count;
    return true;
}

Club* ClubList::findById(int id) {
    for (Node* current = head; current != nullptr; current = current->next) {
        if (current->data.id == id) {
            return &current->data;
        }
    }
    return nullptr;
}

const Club* ClubList::findById(int id) const {
    for (const Node* current = head; current != nullptr; current = current->next) {
        if (current->data.id == id) {
            return &current->data;
        }
    }
    return nullptr;
}

int ClubList::copyPointersTo(const Club** array, int capacity) const {
    int index = 0;
    for (const Node* current = head; current != nullptr && index < capacity;
         current = current->next) {
        array[index++] = &current->data;
    }
    return index;
}

void ClubList::display() const {
    if (head == nullptr) {
        std::cout << "  (No clubs registered.)\n";
        return;
    }
    printTableLine();
    std::cout << "  " << std::left << std::setw(8) << "Club ID"
              << std::setw(30) << "Club Name"
              << std::setw(10) << "Members"
              << std::setw(10) << "Capacity"
              << "State" << "\n";
    printTableLine();
    for (const Node* current = head; current != nullptr; current = current->next) {
        const Club& c = current->data;
        std::cout << "  " << std::left << std::setw(8) << c.id
                  << std::setw(30) << c.name
                  << std::setw(10) << c.memberCount
                  << std::setw(10) << c.capacity
                  << (c.isFull() ? "FULL" : "Open") << "\n";
    }
}
