// =====================================================================
// ActionStack.h  -  Stack (R2) - Linked Nodes
//
// الدور: سجل "آخر تغييرات العضوية" + Undo.
// آخر تغيير حصل هو أول واحد يتلغي (LIFO) - ده بالظبط سلوك الـ Undo.
//
// كل عنصر في الـ Stack هو ActionRecord فيه نوع العملية + نسخة من العضو
// قبل العملية (before) وبعدها (after). ده كفاية عشان نعكس أي عملية.
// مش بنخزن pointers على الأعضاء في الـ Stack، بنخزن نسخ (snapshots)،
// عشان لو العضو اتمسح ميبقاش عندنا dangling pointer في الـ history.
//
// ليه Linked Nodes؟ عدد التغييرات مش معروف مسبقاً، فالـ Stack بيكبر
// على حسب الحاجة. push و pop من الـ top بس → O(1).
// =====================================================================
#ifndef ACTION_STACK_H
#define ACTION_STACK_H

#include "Records.h"
#include <string>

// أنواع العمليات اللي ينفع نعملها Undo
enum class ActionType {
    ADD_MEMBER,      // إضافة عضو (مباشرة أو من قبول طلب)
    REMOVE_MEMBER,   // حذف عضو
    UPDATE_NAME,     // تعديل الاسم
    CHANGE_STATUS,   // Active <-> Suspended
    CHANGE_ROLE,     // Member / Officer / Treasurer / President
    CHANGE_ID        // تغيير الـ ID (بيأثر على الـ BST key)
};

std::string actionTypeToString(ActionType type);

struct ActionRecord {
    int        actionNo;          // رقم مسلسل للعملية
    ActionType type;
    Member     before;            // حالة العضو قبل العملية (للـ ADD مش مستخدمة)
    Member     after;             // حالة العضو بعد العملية (للـ REMOVE مش مستخدمة)
    bool       fromApplication;   // true لو الإضافة جت من قبول طلب في الـ Queue

    ActionRecord();
    ActionRecord(int actionNo, ActionType type, const Member& before,
                 const Member& after, bool fromApplication = false);

    std::string describe() const;  // وصف مقروء للعملية
};

class ActionStack {
private:
    struct Node {
        ActionRecord record;
        Node*        next;   // العنصر اللي تحته
        Node(const ActionRecord& r, Node* n) : record(r), next(n) {}
    };

    Node* topNode;
    int   count;

public:
    ActionStack();
    ~ActionStack();
    ActionStack(const ActionStack&) = delete;          // منع النسخ
    ActionStack& operator=(const ActionStack&) = delete;

    void push(const ActionRecord& record);     // O(1)
    bool pop(ActionRecord& removed);           // false لو فاضي. O(1)
    bool peek(ActionRecord& result) const;     // false لو فاضي. O(1)

    bool isEmpty() const { return topNode == nullptr; }
    int  size() const    { return count; }

    void display(int maxItems) const;          // من الـ top لتحت. O(k)
    void clear();
};

#endif
