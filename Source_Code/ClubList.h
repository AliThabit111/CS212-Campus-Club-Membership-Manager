// =====================================================================
// ClubList.h  -  Singly Linked List لسجلات الأندية (R4)
//
// الدور: بيخزن الأندية (Robotics, Debate, ...) وسعة كل نادي وعدد أعضائه.
// عدد الأندية صغير، فالبحث الخطي O(n) هنا مقبول ومش محتاجين BST للأندية.
// الـ List دي مالكة ذاكرة الـ nodes بتاعتها.
// =====================================================================
#ifndef CLUB_LIST_H
#define CLUB_LIST_H

#include "Records.h"

class ClubList {
private:
    struct Node {
        Club  data;
        Node* next;
        explicit Node(const Club& c) : data(c), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int   count;

public:
    ClubList();
    ~ClubList();
    ClubList(const ClubList&) = delete;            // منع النسخ (double deletion)
    ClubList& operator=(const ClubList&) = delete;

    void insertBack(const Club& club);             // O(1)
    bool removeById(int id);                       // O(n)
    Club*       findById(int id);                  // O(n)
    const Club* findById(int id) const;
    void display() const;                          // O(n)

    // بيملا array بـ pointers على الأندية (بنستخدمها في فحص التوافق). O(n)
    int copyPointersTo(const Club** array, int capacity) const;

    int  size() const    { return count; }
    bool isEmpty() const { return count == 0; }
    void clear();
};

#endif
