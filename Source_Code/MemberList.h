// =====================================================================
// MemberList.h  -  Singly Linked List (R4)
//
// الدور في المشروع: ده "المخزن الأساسي" لكل سجلات الأعضاء.
// - الـ List هي المالكة (owner) للذاكرة: هي اللي بتعمل new وهي اللي بتعمل delete.
// - الـ BST بيشاور على الـ Member اللي جوه الـ node (pointer بس) ومش بيمسح حاجة.
// - عنوان الـ Member جوه الـ node ثابت طول ما الـ node موجودة، فالـ pointer
//   اللي في الـ BST بيفضل صحيح لحد ما نشيل العضو.
//
// ليه Singly Linked؟ إحنا بنمشي على الأعضاء في اتجاه واحد بس (عرض/بحث/حذف)
// ومش محتاجين نرجع لورا، فـ singly كفاية وأبسط.
// =====================================================================
#ifndef MEMBER_LIST_H
#define MEMBER_LIST_H

#include "Records.h"

class MemberList {
private:
    // الـ node: فيها نسخة العضو نفسها (by value) + pointer للي بعدها.
    struct Node {
        Member data;
        Node*  next;
        explicit Node(const Member& m) : data(m), next(nullptr) {}
    };

    Node* head;   // أول عنصر
    Node* tail;   // آخر عنصر (عشان الإضافة في الآخر تبقى O(1))
    int   count;  // عدد العناصر

public:
    MemberList();
    ~MemberList();   // بيمسح كل الـ nodes (منع memory leak)

    // منع النسخ: لو اتنسخت الـ List هيبقى عندنا نسختين بيمسحوا نفس الـ nodes
    // (double deletion)، فقفلنا النسخ خالص.
    MemberList(const MemberList&) = delete;
    MemberList& operator=(const MemberList&) = delete;

    // إضافة عضو في آخر الـ List. بترجع pointer على النسخة المتخزنة
    // (ده اللي بيتحط في الـ BST). O(1)
    Member* insertBack(const Member& member);

    // حذف عضو بالـ ID. بترجع true لو اتمسح. O(n)
    bool removeById(int id);

    // بحث خطي بالـ ID (Linear Search). O(n)
    // بنستخدمه في فحص التوافق (consistency check)، أما البحث العادي فمن الـ BST.
    Member*       findById(int id);
    const Member* findById(int id) const;

    // بحث خطي بالاسم (جزء من الاسم ومش حساس لحالة الحروف). O(n * L)
    // بيطبع النتايج وبيرجع عددها.
    int searchByName(const std::string& text) const;

    // طباعة كل الأعضاء بترتيب الإضافة (traversal). O(n)
    void display() const;

    // بيملا array بـ pointers على كل الأعضاء (عشان الـ Insertion Sort).
    // الـ array لازم تكون حجمها >= size(). بترجع عدد العناصر اللي اتحطت.
    int copyPointersTo(const Member** array, int capacity) const;

    int  size() const    { return count; }
    bool isEmpty() const { return count == 0; }
    void clear();
};

#endif
