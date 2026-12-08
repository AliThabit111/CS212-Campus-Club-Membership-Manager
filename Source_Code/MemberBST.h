// =====================================================================
// MemberBST.h  -  Binary Search Tree (R5)
//
// الدور: "فهرس" (index) للأعضاء بالـ ID عشان البحث يبقى سريع.
// - الـ key = member->id
// - كل node فيها pointer على الـ Member المتخزن في الـ MemberList.
//   يعني مفيش نسخة مكررة من البيانات، ولو عدلنا الاسم في الـ List
//   الـ BST بيشوف التعديل فوراً.
// - الـ BST مش مالك للـ Member: الـ destructor بيمسح الـ nodes بس.
//
// التعامل مع الـ duplicate keys: insert بترفض أي ID موجود وبترجع false.
//
// مهم: لو ID العضو اتغير لازم نشيل الـ node بالـ ID القديم الأول،
// وبعدين نغير الـ ID، وبعدين نعمل insert تاني (عشان ترتيب الشجرة ميبوظش).
// =====================================================================
#ifndef MEMBER_BST_H
#define MEMBER_BST_H

#include "Records.h"

class MemberBST {
private:
    struct Node {
        Member* member;   // pointer غير مالك (non-owning)
        Node*   left;
        Node*   right;
        explicit Node(Member* m) : member(m), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int   count;

    // الدوال المساعدة recursive وبتشتغل على sub-tree
    bool  insertRec(Node*& node, Member* member);
    Node* removeRec(Node* node, int key, bool& removed);
    Node* findMin(Node* node) const;
    void  inorderRec(const Node* node) const;
    void  preorderRec(const Node* node) const;
    void  postorderRec(const Node* node) const;
    void  destroyRec(Node* node);
    int   heightRec(const Node* node) const;

public:
    MemberBST();
    ~MemberBST();
    MemberBST(const MemberBST&) = delete;          // منع النسخ
    MemberBST& operator=(const MemberBST&) = delete;

    // بترجع false لو الـ ID موجود قبل كده (duplicate) أو الـ pointer فاضي.
    // Average O(log n) / Worst O(n)
    bool insert(Member* member);

    // بتشيل الـ node بس (مش بتمسح الـ Member). بترجع false لو الـ key مش موجود.
    // بتتعامل مع 3 حالات: leaf / child واحد / two children.
    bool remove(int key);

    // بحث بالـ ID. بترجع nullptr لو مش موجود. Average O(log n)
    Member*       search(int key);
    const Member* search(int key) const;

    // الـ traversals: كلها O(n)
    void displayInorder() const;     // مترتبة تصاعدي بالـ ID
    void displayPreorder() const;    // Root - Left - Right (بتوضح شكل الشجرة)
    void displayPostorder() const;   // Left - Right - Root

    int  size() const    { return count; }
    bool isEmpty() const { return root == nullptr; }
    int  height() const;             // ارتفاع الشجرة (فاضية = 0)
    void clear();
};

#endif
