// =====================================================================
// ClubManager.h  -  طبقة الدمج (Integration Layer) - R9
//
// ده "المخ" بتاع البرنامج. الـ main بيكلم الـ ClubManager بس، والـ
// ClubManager هو اللي بيكلم الـ 4 structures ويحافظ إنهم متوافقين.
//
// قواعد التزامن (Synchronization Rules):
//  1) أي عضو جديد: يتضاف في الـ MemberList الأول (هي المالكة)، وبعدين
//     الـ pointer بتاعه يتضاف في الـ BST، وبعدين عداد النادي يزيد.
//  2) أي حذف: نشيله من الـ BST الأول (عشان الـ BST ميفضلش شايل pointer
//     على ذاكرة اتمسحت)، وبعدين نمسحه من الـ List، وبعدين العداد يقل.
//  3) تغيير الـ ID: نشيل الـ key القديم من الـ BST ← نغير الـ ID ←
//     نضيف تاني في الـ BST. الـ List مش محتاجة تتغير (نفس الـ node).
//  4) أي تعديل على عضو بيتسجل في الـ Stack (قبل/بعد) عشان الـ Undo.
//  5) طلب العضوية مبيتشالش من الـ Queue إلا بعد ما كل الـ validations
//     تنجح والعضو يتضاف فعلاً.
//  6) كل البحث بالـ ID بيتم من الـ BST (أسرع)، والـ pointer اللي بيرجع
//     بيشاور على نفس السجل اللي في الـ List، فأي تعديل بيظهر في الاتنين.
// =====================================================================
#ifndef CLUB_MANAGER_H
#define CLUB_MANAGER_H

#include "Records.h"
#include "MemberList.h"
#include "ClubList.h"
#include "MemberBST.h"
#include "ApplicationQueue.h"
#include "ActionStack.h"
#include "Sorting.h"
#include <string>

class ClubManager {
private:
    MemberList       members;        // Linked List: المخزن الأساسي للأعضاء (owner)
    ClubList         clubs;          // Linked List: سجلات الأندية
    MemberBST        index;          // BST: فهرس الأعضاء بالـ ID (non-owning)
    ApplicationQueue applications;   // Queue: طلبات العضوية (FIFO)
    ActionStack      history;        // Stack: آخر التغييرات + Undo (LIFO)

    int nextApplicationNo;
    int nextActionNo;

    // دوال داخلية بتطبق قواعد التزامن (1) و (2)
    bool insertMemberRecord(const Member& member, std::string& message);
    bool removeMemberRecord(int memberId);

    void recordAction(ActionType type, const Member& before, const Member& after,
                      bool fromApplication = false);

    // دوال الـ Undo لكل نوع عملية
    bool undoAdd(const ActionRecord& record, std::string& message);
    bool undoRemove(const ActionRecord& record, std::string& message);
    bool undoFieldChange(const ActionRecord& record, std::string& message);
    bool undoIdChange(const ActionRecord& record, std::string& message);

public:
    ClubManager();
    // الـ destructor الافتراضي كفاية: كل structure بتمسح الـ nodes بتاعتها.
    // الترتيب في C++: الأعضاء بيتدمروا بعكس ترتيب تعريفهم، فالـ index (BST)
    // بيتمسح قبل الـ members (List) → مفيش لحظة فيها BST بيشاور على حاجة ممسوحة.

    // ------------------ الأندية (غير قابلة للـ Undo) ------------------
    bool addClub(int clubId, const std::string& name, int capacity, std::string& message);
    bool removeClub(int clubId, std::string& message);
    void displayClubs() const;

    // ------------------ الأعضاء (قابلة للـ Undo) ----------------------
    bool addMember(int id, const std::string& name, int clubId, Role role, std::string& message);
    bool removeMember(int id, std::string& message);
    bool updateName(int id, const std::string& newName, std::string& message);
    bool changeStatus(int id, Status newStatus, std::string& message);
    bool changeRole(int id, Role newRole, std::string& message);
    bool changeId(int oldId, int newId, std::string& message);

    const Member* findMember(int id) const;            // BST search
    int  searchByName(const std::string& text) const;  // Linear search في الـ List
    bool memberExists(int id) const { return index.search(id) != nullptr; }

    void displayMembersListOrder() const;    // Linked List traversal
    void displayInorder() const;             // BST inorder
    void displayPreorder() const;            // BST preorder
    void displayPostorder() const;           // BST postorder
    void displaySortedReport(SortKey key) const;   // Insertion Sort

    // ------------------ الطلبات (Queue) ------------------------------
    bool submitApplication(int applicantId, const std::string& name, int clubId,
                           std::string& message);
    bool approveNextApplication(std::string& message);
    bool rejectNextApplication(std::string& message);
    void displayApplications() const;
    bool hasPendingApplication(int applicantId) const {
        return applications.containsApplicant(applicantId);
    }

    // ------------------ السجل والـ Undo (Stack) -----------------------
    bool undoLastChange(std::string& message);
    void displayHistory(int maxItems) const;

    // ------------------ النظام ---------------------------------------
    bool verifyConsistency(std::string& report) const;
    void displayStatistics() const;
    bool loadSampleData(std::string& message);

    int memberCount() const      { return members.size(); }
    int indexCount() const       { return index.size(); }
    int clubCount() const        { return clubs.size(); }
    int pendingCount() const     { return applications.size(); }
    int historyCount() const     { return history.size(); }
};

#endif
