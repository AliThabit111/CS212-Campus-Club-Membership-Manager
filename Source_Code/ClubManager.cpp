// =====================================================================
// ClubManager.cpp  -  تنفيذ طبقة الدمج وقواعد التزامن
// كل دالة عامة: بتعمل validation الأول، ولو أي شرط فشل بترجع false
// ورسالة توضح السبب من غير ما تغير أي حاجة (no partial updates).
// =====================================================================
#include "ClubManager.h"
#include <iostream>
#include <sstream>

ClubManager::ClubManager() : nextApplicationNo(1), nextActionNo(1) {}

// =====================================================================
//                       دوال داخلية (Sync Rules)
// =====================================================================

// قاعدة (1): List ← BST ← عداد النادي
bool ClubManager::insertMemberRecord(const Member& member, std::string& message) {
    Club* club = clubs.findById(member.clubId);
    if (club == nullptr) {
        message = "Club does not exist.";
        return false;
    }
    Member* stored = members.insertBack(member);   // الـ List بتعمل نسخة وبتملكها
    if (!index.insert(stored)) {
        // مش المفروض يحصل لأننا بنتأكد من الـ duplicate قبلها،
        // بس لو حصل بنرجع الـ List زي ما كانت (rollback) عشان مفيش عدم توافق.
        members.removeById(member.id);
        message = "Internal error: duplicate key in BST, insertion rolled back.";
        return false;
    }
    ++club->memberCount;
    return true;
}

// قاعدة (2): BST الأول ← List ← عداد النادي
bool ClubManager::removeMemberRecord(int memberId) {
    Member* member = index.search(memberId);
    if (member == nullptr) {
        return false;
    }
    const int clubId = member->clubId;   // نحفظه قبل ما الذاكرة تتمسح
    index.remove(memberId);              // بعد السطر ده الـ BST مبقاش شايل الـ pointer
    members.removeById(memberId);        // دلوقتي آمن نمسح الذاكرة نفسها
    member = nullptr;                    // الـ pointer بقى dangling، نصفره
    Club* club = clubs.findById(clubId);
    if (club != nullptr && club->memberCount > 0) {
        --club->memberCount;
    }
    return true;
}

void ClubManager::recordAction(ActionType type, const Member& before, const Member& after,
                               bool fromApplication) {
    history.push(ActionRecord(nextActionNo++, type, before, after, fromApplication));
}

// =====================================================================
//                               الأندية
// =====================================================================
bool ClubManager::addClub(int clubId, const std::string& name, int capacity,
                          std::string& message) {
    if (clubs.findById(clubId) != nullptr) {
        message = "Club ID " + std::to_string(clubId) + " already exists (duplicate ID).";
        return false;
    }
    if (capacity < MIN_CAPACITY || capacity > MAX_CAPACITY) {
        message = "Invalid capacity.";
        return false;
    }
    clubs.insertBack(Club(clubId, name, capacity));
    message = "Club " + std::to_string(clubId) + " (" + name + ") added.";
    return true;
}

bool ClubManager::removeClub(int clubId, std::string& message) {
    const Club* club = clubs.findById(clubId);
    if (club == nullptr) {
        message = "Club " + std::to_string(clubId) + " not found.";
        return false;
    }
    if (club->memberCount > 0) {
        message = "Cannot remove club " + std::to_string(clubId) + ": it still has " +
                  std::to_string(club->memberCount) + " member(s).";
        return false;
    }
    if (applications.containsClub(clubId)) {
        message = "Cannot remove club " + std::to_string(clubId) +
                  ": it has pending applications in the queue.";
        return false;
    }
    clubs.removeById(clubId);
    message = "Club " + std::to_string(clubId) + " removed.";
    return true;
}

void ClubManager::displayClubs() const {
    clubs.display();
}

// =====================================================================
//                               الأعضاء
// =====================================================================
bool ClubManager::addMember(int id, const std::string& name, int clubId, Role role,
                            std::string& message) {
    // validations قبل أي تعديل
    if (index.search(id) != nullptr) {
        message = "Member ID " + std::to_string(id) + " already exists (duplicate ID).";
        return false;
    }
    if (applications.containsApplicant(id)) {
        message = "ID " + std::to_string(id) +
                  " has a pending application. Approve or reject it from the queue instead.";
        return false;
    }
    const Club* club = clubs.findById(clubId);
    if (club == nullptr) {
        message = "Club " + std::to_string(clubId) + " not found.";
        return false;
    }
    if (club->isFull()) {
        message = "Club " + std::to_string(clubId) + " is full (" +
                  std::to_string(club->capacity) + " members).";
        return false;
    }

    Member newMember(id, name, clubId, role, Status::ACTIVE);
    if (!insertMemberRecord(newMember, message)) {
        return false;
    }
    recordAction(ActionType::ADD_MEMBER, Member(), newMember);
    message = "Member " + std::to_string(id) + " (" + name + ") added to club " +
              std::to_string(clubId) + ".";
    return true;
}

bool ClubManager::removeMember(int id, std::string& message) {
    const Member* member = index.search(id);
    if (member == nullptr) {
        message = "Member " + std::to_string(id) + " not found.";
        return false;
    }
    const Member snapshot = *member;   // نسخة كاملة قبل الحذف (عشان الـ Undo)
    removeMemberRecord(id);
    recordAction(ActionType::REMOVE_MEMBER, snapshot, Member());
    message = "Member " + std::to_string(id) + " (" + snapshot.name + ") removed.";
    return true;
}

bool ClubManager::updateName(int id, const std::string& newName, std::string& message) {
    Member* member = index.search(id);
    if (member == nullptr) {
        message = "Member " + std::to_string(id) + " not found.";
        return false;
    }
    if (member->name == newName) {
        message = "The new name is the same as the current name. Nothing changed.";
        return false;
    }
    const Member before = *member;
    member->name = newName;   // التعديل على السجل الوحيد (List و BST شايفينه)
    recordAction(ActionType::UPDATE_NAME, before, *member);
    message = "Name updated for member " + std::to_string(id) + ".";
    return true;
}

bool ClubManager::changeStatus(int id, Status newStatus, std::string& message) {
    Member* member = index.search(id);
    if (member == nullptr) {
        message = "Member " + std::to_string(id) + " not found.";
        return false;
    }
    if (member->status == newStatus) {
        message = "Member is already " + statusToString(newStatus) + ". Nothing changed.";
        return false;
    }
    const Member before = *member;
    member->status = newStatus;
    recordAction(ActionType::CHANGE_STATUS, before, *member);
    message = "Status of member " + std::to_string(id) + " changed: " +
              statusToString(before.status) + " -> " + statusToString(newStatus) + ".";
    return true;
}

bool ClubManager::changeRole(int id, Role newRole, std::string& message) {
    Member* member = index.search(id);
    if (member == nullptr) {
        message = "Member " + std::to_string(id) + " not found.";
        return false;
    }
    if (member->role == newRole) {
        message = "Member already has role " + roleToString(newRole) + ". Nothing changed.";
        return false;
    }
    const Member before = *member;
    member->role = newRole;
    recordAction(ActionType::CHANGE_ROLE, before, *member);
    message = "Role of member " + std::to_string(id) + " changed: " +
              roleToString(before.role) + " -> " + roleToString(newRole) + ".";
    return true;
}

// قاعدة (3): تغيير الـ key لازم يعدي على الـ BST (remove ثم insert)
bool ClubManager::changeId(int oldId, int newId, std::string& message) {
    Member* member = index.search(oldId);
    if (member == nullptr) {
        message = "Member " + std::to_string(oldId) + " not found.";
        return false;
    }
    if (oldId == newId) {
        message = "New ID is the same as the old ID. Nothing changed.";
        return false;
    }
    if (index.search(newId) != nullptr) {
        message = "ID " + std::to_string(newId) + " is already used by another member.";
        return false;
    }
    if (applications.containsApplicant(newId)) {
        message = "ID " + std::to_string(newId) + " is reserved by a pending application.";
        return false;
    }

    const Member before = *member;
    index.remove(oldId);          // 1) نشيل الـ key القديم (الـ Member نفسه لسه في الـ List)
    member->id = newId;           // 2) نغير الـ ID في السجل
    if (!index.insert(member)) {  // 3) نضيفه بالـ key الجديد
        // rollback احتياطي: نرجع كل حاجة زي ما كانت
        member->id = oldId;
        index.insert(member);
        message = "Internal error while re-indexing. Change rolled back.";
        return false;
    }
    recordAction(ActionType::CHANGE_ID, before, *member);
    message = "Member ID changed: " + std::to_string(oldId) + " -> " +
              std::to_string(newId) + " (BST re-indexed).";
    return true;
}

const Member* ClubManager::findMember(int id) const {
    return index.search(id);
}

int ClubManager::searchByName(const std::string& text) const {
    return members.searchByName(text);
}

void ClubManager::displayMembersListOrder() const { members.display(); }
void ClubManager::displayInorder() const          { index.displayInorder(); }
void ClubManager::displayPreorder() const         { index.displayPreorder(); }
void ClubManager::displayPostorder() const        { index.displayPostorder(); }

// تقرير مترتب: بننسخ pointers من الـ List لـ array ديناميكية، نرتبها
// بالـ Insertion Sort، نطبعها، وبعدين نمسح الـ array (الأعضاء نفسهم مبيتمسحوش).
void ClubManager::displaySortedReport(SortKey key) const {
    const int n = members.size();
    if (n == 0) {
        std::cout << "  (No members to sort.)\n";
        return;
    }
    const Member** sorted = new const Member*[n];
    members.copyPointersTo(sorted, n);
    const long comparisons = insertionSort(sorted, n, key);

    std::cout << "  Sorted by " << (key == SortKey::BY_NAME ? "name" : "club, then name")
              << " using Insertion Sort\n";
    printMemberTableHeader();
    for (int i = 0; i < n; ++i) {
        printMemberRow(*sorted[i]);
    }
    std::cout << "  Members sorted: " << n << " | key comparisons: " << comparisons
              << " | worst case n(n-1)/2 = " << (static_cast<long>(n) * (n - 1) / 2) << "\n";
    delete[] sorted;    // new[] لازم يقابله delete[]
}

// =====================================================================
//                         الطلبات (Queue)
// =====================================================================
bool ClubManager::submitApplication(int applicantId, const std::string& name, int clubId,
                                    std::string& message) {
    if (applications.isFull()) {
        message = "Application queue is full (" + std::to_string(applications.capacity()) +
                  " pending). Process some applications first.";
        return false;
    }
    if (index.search(applicantId) != nullptr) {
        message = "ID " + std::to_string(applicantId) + " is already a member (duplicate ID).";
        return false;
    }
    if (applications.containsApplicant(applicantId)) {
        message = "ID " + std::to_string(applicantId) + " already has a pending application.";
        return false;
    }
    const Club* club = clubs.findById(clubId);
    if (club == nullptr) {
        message = "Club " + std::to_string(clubId) + " not found.";
        return false;
    }
    const Application application(nextApplicationNo, applicantId, name, clubId);
    applications.enqueue(application);
    ++nextApplicationNo;
    message = "Application #" + std::to_string(application.applicationNo) +
              " submitted. Position in queue: " + std::to_string(applications.size()) + ".";
    if (club->isFull()) {
        message += " Note: club " + std::to_string(clubId) +
                   " is currently full; approval will fail until a place is free.";
    }
    return true;
}

// قاعدة (5): front → validate → insert → push history → وبعدين بس dequeue
bool ClubManager::approveNextApplication(std::string& message) {
    Application application;
    if (!applications.front(application)) {
        message = "No pending applications.";
        return false;
    }

    const std::string head = "Application #" + std::to_string(application.applicationNo) +
                             " (ID " + std::to_string(application.applicantId) + ")";
    std::string reason;
    const Club* club = clubs.findById(application.clubId);
    if (index.search(application.applicantId) != nullptr) {
        reason = "ID is already used by an existing member";
    } else if (club == nullptr) {
        reason = "club " + std::to_string(application.clubId) + " no longer exists";
    } else if (club->isFull()) {
        reason = "club " + std::to_string(application.clubId) + " is full";
    }
    if (!reason.empty()) {
        message = head + " cannot be approved: " + reason +
                  ". It stays at the front of the queue (not dequeued). "
                  "Free a place or reject it.";
        return false;
    }

    Member newMember(application.applicantId, application.name, application.clubId,
                     Role::MEMBER, Status::ACTIVE);
    if (!insertMemberRecord(newMember, message)) {
        message = head + " cannot be approved: " + message + " It stays in the queue.";
        return false;
    }
    recordAction(ActionType::ADD_MEMBER, Member(), newMember, true);

    Application removed;
    applications.dequeue(removed);   // دلوقتي بس آمن نشيله من الـ Queue
    message = head + " approved. " + application.name + " joined club " +
              std::to_string(application.clubId) + " as Member.";
    return true;
}

bool ClubManager::rejectNextApplication(std::string& message) {
    Application removed;
    if (!applications.dequeue(removed)) {
        message = "No pending applications.";
        return false;
    }
    message = "Application #" + std::to_string(removed.applicationNo) + " (ID " +
              std::to_string(removed.applicantId) + ", " + removed.name +
              ") rejected and removed from the queue.";
    return true;
}

void ClubManager::displayApplications() const {
    applications.display();
}

// =====================================================================
//                         الـ Undo (Stack)
// =====================================================================
// الـ Undo بيعكس آخر عملية بس (LIFO). قبل ما يعكس بيتأكد إن العكس آمن.
// لو مش آمن (مثلاً النادي اتمسح بعد حذف العضو) بيرفض ويشيل السجل
// من الـ Stack مع رسالة واضحة، عشان السجل ده ميفضلش يقفل باقي الـ Undo.
bool ClubManager::undoLastChange(std::string& message) {
    ActionRecord record;
    if (!history.pop(record)) {
        message = "Nothing to undo (history stack is empty).";
        return false;
    }

    bool ok = false;
    switch (record.type) {
        case ActionType::ADD_MEMBER:    ok = undoAdd(record, message);         break;
        case ActionType::REMOVE_MEMBER: ok = undoRemove(record, message);      break;
        case ActionType::UPDATE_NAME:
        case ActionType::CHANGE_STATUS:
        case ActionType::CHANGE_ROLE:   ok = undoFieldChange(record, message); break;
        case ActionType::CHANGE_ID:     ok = undoIdChange(record, message);    break;
    }
    if (ok) {
        message = "Undone " + record.describe() + "\n  -> " + message;
    } else {
        message = "Undo of " + record.describe() + " is not possible: " + message +
                  "\n  The record was removed from history; no data was changed.";
    }
    return ok;
}

// عكس الإضافة = حذف العضو من الـ BST والـ List
bool ClubManager::undoAdd(const ActionRecord& record, std::string& message) {
    if (index.search(record.after.id) == nullptr) {
        message = "member " + std::to_string(record.after.id) + " no longer exists";
        return false;
    }
    removeMemberRecord(record.after.id);
    message = "member " + std::to_string(record.after.id) + " removed from list and BST.";
    if (record.fromApplication) {
        message += " (The application is NOT returned to the queue.)";
    }
    return true;
}

// عكس الحذف = نرجع النسخة المحفوظة (before) للـ List والـ BST
bool ClubManager::undoRemove(const ActionRecord& record, std::string& message) {
    const Member& old = record.before;
    if (index.search(old.id) != nullptr) {
        message = "ID " + std::to_string(old.id) + " is now used by another member";
        return false;
    }
    const Club* club = clubs.findById(old.clubId);
    if (club == nullptr) {
        message = "club " + std::to_string(old.clubId) + " no longer exists";
        return false;
    }
    if (club->isFull()) {
        message = "club " + std::to_string(old.clubId) + " is now full";
        return false;
    }
    if (!insertMemberRecord(old, message)) {
        return false;
    }
    message = "member " + std::to_string(old.id) + " restored to list and BST with role " +
              roleToString(old.role) + " and status " + statusToString(old.status) + ".";
    return true;
}

// عكس تعديل الاسم/الحالة/الدور: نرجع الحقل من before
bool ClubManager::undoFieldChange(const ActionRecord& record, std::string& message) {
    Member* member = index.search(record.after.id);
    if (member == nullptr) {
        message = "member " + std::to_string(record.after.id) + " no longer exists";
        return false;
    }
    if (record.type == ActionType::UPDATE_NAME) {
        member->name = record.before.name;
        message = "name restored to '" + member->name + "'.";
    } else if (record.type == ActionType::CHANGE_STATUS) {
        member->status = record.before.status;
        message = "status restored to " + statusToString(member->status) + ".";
    } else {
        member->role = record.before.role;
        message = "role restored to " + roleToString(member->role) + ".";
    }
    return true;
}

// عكس تغيير الـ ID: نفس قاعدة (3) بس في الاتجاه العكسي
bool ClubManager::undoIdChange(const ActionRecord& record, std::string& message) {
    Member* member = index.search(record.after.id);
    if (member == nullptr) {
        message = "member " + std::to_string(record.after.id) + " no longer exists";
        return false;
    }
    if (index.search(record.before.id) != nullptr) {
        message = "old ID " + std::to_string(record.before.id) + " is now used by another member";
        return false;
    }
    index.remove(record.after.id);
    member->id = record.before.id;
    index.insert(member);
    message = "ID restored " + std::to_string(record.after.id) + " -> " +
              std::to_string(record.before.id) + " (BST re-indexed).";
    return true;
}

void ClubManager::displayHistory(int maxItems) const {
    history.display(maxItems);
}

// =====================================================================
//                               النظام
// =====================================================================

// فحص التوافق: بيتأكد إن الـ List والـ BST وعدادات الأندية متطابقين.
// بنستخدمه في الاختبارات وفي العرض قدام الدكتور بعد أي عملية.
bool ClubManager::verifyConsistency(std::string& report) const {
    std::ostringstream out;
    bool ok = true;
    const int n = members.size();

    if (n != index.size()) {
        out << "  [X] List size (" << n << ") != BST size (" << index.size() << ")\n";
        ok = false;
    } else {
        out << "  [OK] List size == BST size == " << n << "\n";
    }

    // كل عضو في الـ List لازم الـ BST يلاقيه ويشاور على نفس العنوان بالظبط
    if (n > 0) {
        const Member** all = new const Member*[n];
        members.copyPointersTo(all, n);
        int mismatches = 0;
        int missingClubs = 0;
        for (int i = 0; i < n; ++i) {
            if (index.search(all[i]->id) != all[i]) {
                ++mismatches;
            }
            if (clubs.findById(all[i]->clubId) == nullptr) {
                ++missingClubs;
            }
        }
        if (mismatches == 0) {
            out << "  [OK] Every list record is indexed by the BST (same address)\n";
        } else {
            out << "  [X] " << mismatches << " record(s) not correctly indexed\n";
            ok = false;
        }
        if (missingClubs > 0) {
            out << "  [X] " << missingClubs << " member(s) belong to a missing club\n";
            ok = false;
        }

        // عداد كل نادي لازم يساوي عدد أعضائه الفعلي في الـ List
        const int clubTotal = clubs.size();
        if (clubTotal > 0) {
            const Club** allClubs = new const Club*[clubTotal];
            clubs.copyPointersTo(allClubs, clubTotal);
            int wrongCounts = 0;
            for (int c = 0; c < clubTotal; ++c) {
                int actual = 0;
                for (int i = 0; i < n; ++i) {
                    if (all[i]->clubId == allClubs[c]->id) {
                        ++actual;
                    }
                }
                if (actual != allClubs[c]->memberCount) {
                    ++wrongCounts;
                }
            }
            delete[] allClubs;
            if (wrongCounts == 0) {
                out << "  [OK] Club member counters match the stored records\n";
            } else {
                out << "  [X] " << wrongCounts << " club counter(s) are wrong\n";
                ok = false;
            }
        }
        delete[] all;
    }
    out << (ok ? "  RESULT: CONSISTENT" : "  RESULT: INCONSISTENT");
    report = out.str();
    return ok;
}

void ClubManager::displayStatistics() const {
    std::cout << "  Clubs: " << clubs.size()
              << " | Members (Linked List): " << members.size()
              << " | BST nodes: " << index.size()
              << " | BST height: " << index.height() << "\n"
              << "  Pending applications (Queue): " << applications.size() << " / "
              << applications.capacity()
              << " | Changes in history (Stack): " << history.size() << "\n";
}

// بيانات تجريبية للعرض. بتشتغل بس لو النظام فاضي تماماً،
// ومش بتتسجل في الـ history (عشان الـ Undo ميمسحش بيانات العرض).
bool ClubManager::loadSampleData(std::string& message) {
    if (!clubs.isEmpty() || !members.isEmpty() || !applications.isEmpty() ||
        !history.isEmpty()) {
        message = "Sample data can only be loaded into an empty system.";
        return false;
    }
    clubs.insertBack(Club(10, "Robotics Club", 5));
    clubs.insertBack(Club(20, "Debate Club", 4));
    clubs.insertBack(Club(30, "Chess Club", 2));

    // ترتيب الإضافة مختار عشان الـ BST يطلع متوازن تقريباً (مش skewed)
    const Member sample[] = {
        Member(2024015, "Karim Adel",  10, Role::MEMBER,    Status::ACTIVE),
        Member(2024007, "Laila Samir", 20, Role::OFFICER,   Status::ACTIVE),
        Member(2024022, "Hany Fouad",  20, Role::MEMBER,    Status::ACTIVE),
        Member(2024001, "Mona Hassan", 10, Role::PRESIDENT, Status::ACTIVE),
        Member(2024010, "Nour Ahmed",  30, Role::TREASURER, Status::ACTIVE),
        Member(2024030, "Ziad Tarek",  30, Role::MEMBER,    Status::SUSPENDED)
    };
    std::string ignored;
    for (const Member& m : sample) {
        insertMemberRecord(m, ignored);
    }

    applications.enqueue(Application(nextApplicationNo++, 2024040, "Salma Magdy", 20));
    applications.enqueue(Application(nextApplicationNo++, 2024050, "Youssef Nabil", 30));
    applications.enqueue(Application(nextApplicationNo++, 2024045, "Farida Ali", 10));

    message = "Sample data loaded: 3 clubs, 6 members, 3 pending applications.";
    return true;
}
