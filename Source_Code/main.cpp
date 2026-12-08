// =====================================================================
// main.cpp  -  واجهة المستخدم (Console Menu) - R7
//
// الـ main مسؤول بس عن: عرض المنيو، قراءة المدخلات، وطباعة النتيجة.
// مفيش أي منطق خاص بالـ data structures هنا، كله في ClubManager.
// كل handler بيرجع فوراً لو الـ input خلص (EOF) عشان البرنامج يقفل بأمان.
// =====================================================================
#include "ClubManager.h"
#include "InputUtils.h"
#include <iostream>
#include <string>

// طباعة نتيجة العملية بشكل موحد
static void report(bool success, const std::string& message) {
    std::cout << (success ? "  [OK] " : "  [!] ") << message << "\n";
}

static void printMenu() {
    std::cout << "\n=================== CAMPUS CLUB MEMBERSHIP MANAGER ===================\n"
              << " Clubs (Linked List)                Members (Linked List + BST)\n"
              << "  1. Add club                        4. Add member directly\n"
              << "  2. Remove club                     5. Remove member\n"
              << "  3. List clubs                      6. Search member by ID (BST)\n"
              << "                                     7. Search members by name\n"
              << " Applications (Queue)                8. Update member name\n"
              << " 15. Submit application              9. Change member status\n"
              << " 16. View pending applications      10. Change member role\n"
              << " 17. Approve next application       11. Change member ID\n"
              << " 18. Reject next application        12. Display members (list order)\n"
              << "                                    13. BST traversals\n"
              << " History (Stack)                    14. Sorted report (Insertion Sort)\n"
              << " 19. View recent changes\n"
              << " 20. Undo last change               System\n"
              << "                                    21. Statistics & consistency check\n"
              << "                                    22. Load sample data\n"
              << "  0. Exit\n"
              << "======================================================================\n";
}

// ----------------------------- Handlers ------------------------------
static void handleAddClub(ClubManager& manager) {
    int id, capacity;
    std::string name, message;
    if (!readInt("  Club ID (1-9999): ", MIN_CLUB_ID, MAX_CLUB_ID, id)) return;
    if (!readText("  Club name: ", MAX_NAME_LENGTH, name)) return;
    if (!readInt("  Capacity (1-500): ", MIN_CAPACITY, MAX_CAPACITY, capacity)) return;
    const bool ok = manager.addClub(id, name, capacity, message);
    report(ok, message);
}

static void handleRemoveClub(ClubManager& manager) {
    int id;
    std::string message;
    if (!readInt("  Club ID to remove: ", MIN_CLUB_ID, MAX_CLUB_ID, id)) return;
    const bool ok = manager.removeClub(id, message);
    report(ok, message);
}

static bool readRole(Role& role) {
    int number;
    if (!readInt("  Role (1=Member, 2=Officer, 3=Treasurer, 4=President): ", 1, 4, number)) {
        return false;
    }
    role = roleFromNumber(number);
    return true;
}

static bool readMemberId(const std::string& prompt, int& id) {
    return readInt(prompt, MIN_MEMBER_ID, MAX_MEMBER_ID, id);
}

static void handleAddMember(ClubManager& manager) {
    int id, clubId;
    Role role;
    std::string name, message;
    if (!readMemberId("  Member ID (1-999999999): ", id)) return;
    // فحص مبكر للـ duplicate عشان منطلبش باقي البيانات على الفاضي
    if (manager.memberExists(id)) {
        report(false, "Member ID " + std::to_string(id) + " already exists (duplicate ID).");
        return;
    }
    if (!readText("  Full name: ", MAX_NAME_LENGTH, name)) return;
    if (!readInt("  Club ID: ", MIN_CLUB_ID, MAX_CLUB_ID, clubId)) return;
    if (!readRole(role)) return;
    const bool ok = manager.addMember(id, name, clubId, role, message);
    report(ok, message);
}

static void handleRemoveMember(ClubManager& manager) {
    int id;
    std::string message;
    if (!readMemberId("  Member ID to remove: ", id)) return;
    const bool ok = manager.removeMember(id, message);
    report(ok, message);
}

static void handleSearchById(const ClubManager& manager) {
    int id;
    if (!readMemberId("  Member ID to search: ", id)) return;
    const Member* member = manager.findMember(id);
    if (member == nullptr) {
        report(false, "Member " + std::to_string(id) + " not found.");
        return;
    }
    std::cout << "  Found in BST:\n";
    printMemberTableHeader();
    printMemberRow(*member);
}

static void handleSearchByName(const ClubManager& manager) {
    std::string text;
    if (!readText("  Name or part of name: ", MAX_NAME_LENGTH, text)) return;
    const int found = manager.searchByName(text);
    if (found == 0) {
        report(false, "No member name contains '" + text + "'.");
    } else {
        std::cout << "  " << found << " match(es) found by linear search.\n";
    }
}

static void handleUpdateName(ClubManager& manager) {
    int id;
    std::string name, message;
    if (!readMemberId("  Member ID: ", id)) return;
    if (!manager.memberExists(id)) {
        report(false, "Member " + std::to_string(id) + " not found.");
        return;
    }
    if (!readText("  New name: ", MAX_NAME_LENGTH, name)) return;
    const bool ok = manager.updateName(id, name, message);
    report(ok, message);
}

static void handleChangeStatus(ClubManager& manager) {
    int id, number;
    std::string message;
    if (!readMemberId("  Member ID: ", id)) return;
    if (!manager.memberExists(id)) {
        report(false, "Member " + std::to_string(id) + " not found.");
        return;
    }
    if (!readInt("  New status (1=Active, 2=Suspended): ", 1, 2, number)) return;
    const bool ok = manager.changeStatus(id, statusFromNumber(number), message);
    report(ok, message);
}

static void handleChangeRole(ClubManager& manager) {
    int id;
    Role role;
    std::string message;
    if (!readMemberId("  Member ID: ", id)) return;
    if (!manager.memberExists(id)) {
        report(false, "Member " + std::to_string(id) + " not found.");
        return;
    }
    if (!readRole(role)) return;
    const bool ok = manager.changeRole(id, role, message);
    report(ok, message);
}

static void handleChangeId(ClubManager& manager) {
    int oldId, newId;
    std::string message;
    if (!readMemberId("  Current member ID: ", oldId)) return;
    if (!manager.memberExists(oldId)) {
        report(false, "Member " + std::to_string(oldId) + " not found.");
        return;
    }
    if (!readMemberId("  New member ID: ", newId)) return;
    const bool ok = manager.changeId(oldId, newId, message);
    report(ok, message);
}

static void handleTraversals(const ClubManager& manager) {
    std::cout << "  -- Inorder (Left, Root, Right) = ascending ID --\n";
    manager.displayInorder();
    std::cout << "  -- Preorder (Root, Left, Right) --\n";
    manager.displayPreorder();
    std::cout << "  -- Postorder (Left, Right, Root) --\n";
    manager.displayPostorder();
}

static void handleSortedReport(const ClubManager& manager) {
    int choice;
    if (!readInt("  Sort by (1=Name, 2=Club then name): ", 1, 2, choice)) return;
    manager.displaySortedReport(choice == 1 ? SortKey::BY_NAME : SortKey::BY_CLUB_THEN_NAME);
}

static void handleSubmitApplication(ClubManager& manager) {
    int id, clubId;
    std::string name, message;
    if (!readMemberId("  Applicant ID (1-999999999): ", id)) return;
    if (manager.memberExists(id)) {
        report(false, "ID " + std::to_string(id) + " is already a member (duplicate ID).");
        return;
    }
    if (manager.hasPendingApplication(id)) {
        report(false, "ID " + std::to_string(id) + " already has a pending application.");
        return;
    }
    if (!readText("  Applicant full name: ", MAX_NAME_LENGTH, name)) return;
    if (!readInt("  Club ID to join: ", MIN_CLUB_ID, MAX_CLUB_ID, clubId)) return;
    const bool ok = manager.submitApplication(id, name, clubId, message);
    report(ok, message);
}

static void handleConsistency(const ClubManager& manager) {
    manager.displayStatistics();
    std::string text;
    manager.verifyConsistency(text);
    std::cout << text << "\n";
}

// ------------------------------- main --------------------------------
int main() {
    ClubManager manager;   // كل الـ structures جواه، وبتتمسح تلقائي في آخر main
    std::string message;

    std::cout << "CS212 Data Structures - Project 106: Campus Club Membership Manager\n";

    while (true) {
        printMenu();
        int choice;
        if (!readInt("Choose an option (0-22): ", 0, 22, choice)) {
            std::cout << "\nInput ended. Exiting safely.\n";
            break;
        }
        std::cout << "\n";
        switch (choice) {
            case 1:  handleAddClub(manager);                break;
            case 2:  handleRemoveClub(manager);             break;
            case 3:  manager.displayClubs();                break;
            case 4:  handleAddMember(manager);              break;
            case 5:  handleRemoveMember(manager);           break;
            case 6:  handleSearchById(manager);             break;
            case 7:  handleSearchByName(manager);           break;
            case 8:  handleUpdateName(manager);             break;
            case 9:  handleChangeStatus(manager);           break;
            case 10: handleChangeRole(manager);             break;
            case 11: handleChangeId(manager);               break;
            case 12: manager.displayMembersListOrder();     break;
            case 13: handleTraversals(manager);             break;
            case 14: handleSortedReport(manager);           break;
            case 15: handleSubmitApplication(manager);      break;
            case 16: manager.displayApplications();         break;
            case 17: {
                const bool ok = manager.approveNextApplication(message);
                report(ok, message);
                break;
            }
            case 18: {
                const bool ok = manager.rejectNextApplication(message);
                report(ok, message);
                break;
            }
            case 19: manager.displayHistory(10);            break;
            case 20: {
                const bool ok = manager.undoLastChange(message);
                report(ok, message);
                break;
            }
            case 21: handleConsistency(manager);            break;
            case 22: {
                const bool ok = manager.loadSampleData(message);
                report(ok, message);
                break;
            }
            case 0:
                std::cout << "Goodbye. All memory is released by the destructors.\n";
                return 0;
        }
        if (std::cin.eof()) {
            std::cout << "\nInput ended. Exiting safely.\n";
            break;
        }
    }
    return 0;
}
