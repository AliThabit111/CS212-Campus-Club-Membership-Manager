// =====================================================================
// unit_tests.cpp
// اختبار كل data structure لوحدها قبل الدمج (Phase 4).
// التشغيل: شوف README.md. البرنامج بيطبع PASS/FAIL لكل اختبار.
// =====================================================================
#include "../Source_Code/Records.h"
#include "../Source_Code/MemberList.h"
#include "../Source_Code/ClubList.h"
#include "../Source_Code/MemberBST.h"
#include "../Source_Code/ApplicationQueue.h"
#include "../Source_Code/ActionStack.h"
#include "../Source_Code/Sorting.h"
#include <iostream>
#include <string>

static int passed = 0;
static int failed = 0;

// بيسجل نتيجة اختبار واحد
static void check(bool condition, const std::string& testName) {
    if (condition) {
        ++passed;
        std::cout << "[PASS] " << testName << "\n";
    } else {
        ++failed;
        std::cout << "[FAIL] " << testName << "\n";
    }
}

static Member makeMember(int id, const std::string& name, int club = 10) {
    return Member(id, name, club, Role::MEMBER, Status::ACTIVE);
}

// ----------------------------- Stack ---------------------------------
static void testStack() {
    std::cout << "\n--- ActionStack ---\n";
    ActionStack stack;
    ActionRecord out;
    check(stack.isEmpty() && stack.size() == 0, "S1 new stack is empty");
    check(!stack.pop(out), "S2 pop on empty stack returns false (underflow)");
    check(!stack.peek(out), "S3 peek on empty stack returns false");

    Member m = makeMember(1, "A");
    stack.push(ActionRecord(1, ActionType::ADD_MEMBER, Member(), m));
    check(stack.size() == 1 && stack.peek(out) && out.actionNo == 1,
          "S4 single element: push then peek returns it");

    stack.push(ActionRecord(2, ActionType::CHANGE_ROLE, m, m));
    stack.push(ActionRecord(3, ActionType::CHANGE_STATUS, m, m));
    bool lifo = stack.pop(out) && out.actionNo == 3 &&
                stack.pop(out) && out.actionNo == 2 &&
                stack.pop(out) && out.actionNo == 1;
    check(lifo, "S5 LIFO order: pops 3, 2, 1");
    check(stack.isEmpty(), "S6 stack empty after popping all");
}

// ----------------------------- Queue ---------------------------------
static void testQueue() {
    std::cout << "\n--- ApplicationQueue ---\n";
    ApplicationQueue queue;
    Application out;
    check(queue.isEmpty() && queue.size() == 0, "Q1 new queue is empty");
    check(!queue.dequeue(out), "Q2 dequeue on empty queue returns false");
    check(!queue.front(out), "Q3 front on empty queue returns false");

    for (int i = 1; i <= MAX_PENDING_APPLICATIONS; ++i) {
        queue.enqueue(Application(i, 1000 + i, "App", 10));
    }
    check(queue.isFull() && queue.size() == MAX_PENDING_APPLICATIONS,
          "Q4 queue full after capacity enqueues");
    check(!queue.enqueue(Application(99, 9999, "X", 10)),
          "Q5 enqueue on full queue returns false (overflow)");

    bool fifo = queue.dequeue(out) && out.applicationNo == 1 &&
                queue.dequeue(out) && out.applicationNo == 2;
    check(fifo, "Q6 FIFO order: first two dequeued are 1 then 2");

    // اختبار اللف الدائري: نضيف تاني بعد ما فضينا مكانين
    check(queue.enqueue(Application(11, 1011, "W1", 20)) &&
          queue.enqueue(Application(12, 1012, "W2", 20)),
          "Q7 wrap-around: enqueue succeeds after dequeues");
    check(queue.front(out) && out.applicationNo == 3,
          "Q8 front is still application 3 after wrap-around");
    check(queue.containsApplicant(1012) && !queue.containsApplicant(1001),
          "Q9 containsApplicant finds pending, ignores dequeued");
    check(queue.containsClub(20) && !queue.containsClub(30), "Q10 containsClub");

    int drained = 0;
    while (queue.dequeue(out)) { ++drained; }
    check(drained == MAX_PENDING_APPLICATIONS && out.applicationNo == 12,
          "Q11 drain: all items come out, last is 12");
}

// --------------------------- Linked List -----------------------------
static void testMemberList() {
    std::cout << "\n--- MemberList ---\n";
    MemberList list;
    check(list.isEmpty() && !list.removeById(5), "L1 remove from empty list returns false");
    check(list.findById(5) == nullptr, "L2 find on empty list returns nullptr");

    Member* p1 = list.insertBack(makeMember(1, "One"));
    check(list.size() == 1 && list.findById(1) == p1, "L3 single node insert and find");
    check(list.removeById(1) && list.isEmpty(), "L4 remove only node -> empty");

    list.insertBack(makeMember(1, "One"));
    list.insertBack(makeMember(2, "Two"));
    list.insertBack(makeMember(3, "Three"));
    check(list.removeById(1) && list.findById(2) != nullptr, "L5 remove head");
    check(list.removeById(3) && list.size() == 1, "L6 remove tail");
    // بعد حذف الـ tail لازم الإضافة في الآخر تشتغل صح
    list.insertBack(makeMember(4, "Four"));
    const Member* arr[5];
    int n = list.copyPointersTo(arr, 5);
    check(n == 2 && arr[0]->id == 2 && arr[1]->id == 4, "L7 tail updated correctly after tail removal");
    check(!list.removeById(99), "L8 remove nonexistent ID returns false");
    list.insertBack(makeMember(5, "Middle"));
    list.insertBack(makeMember(6, "Last"));
    check(list.removeById(4) && list.findById(4) == nullptr && list.size() == 3,
          "L9 remove middle node");
}

static void testClubList() {
    std::cout << "\n--- ClubList ---\n";
    ClubList clubs;
    check(clubs.findById(1) == nullptr && !clubs.removeById(1), "C1 empty club list");
    clubs.insertBack(Club(10, "Robotics", 2));
    clubs.insertBack(Club(20, "Debate", 3));
    Club* c = clubs.findById(10);
    check(c != nullptr && c->name == "Robotics", "C2 find club");
    c->memberCount = 2;
    check(clubs.findById(10)->isFull(), "C3 capacity: club full when count == capacity");
    check(clubs.removeById(10) && clubs.size() == 1, "C4 remove club");
}

// ------------------------------- BST ---------------------------------
static void testBST() {
    std::cout << "\n--- MemberBST ---\n";
    MemberList store;   // الـ List مالكة الأعضاء، والـ BST بيشاور عليهم بس
    MemberBST bst;
    check(bst.isEmpty() && bst.search(50) == nullptr, "B1 search on empty BST");
    check(!bst.remove(50), "B2 remove on empty BST returns false");

    // شكل الشجرة بعد الإضافة:
    //   50 = root
    //   30 (left of 50)  ,  70 (right of 50)
    //   20, 40 = children of 30   ,   60, 80 = children of 70
    //   90 = right child of 80
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 90};
    for (int k : keys) {
        bst.insert(store.insertBack(makeMember(k, "M" + std::to_string(k))));
    }
    check(bst.size() == 8 && bst.height() == 4, "B3 insert 8 keys, height 4");

    Member dup = makeMember(40, "Duplicate");
    check(!bst.insert(&dup) && bst.size() == 8, "B4 duplicate key rejected");
    check(bst.search(60) == store.findById(60), "B5 BST points to the SAME record as the list");

    store.findById(60)->name = "Renamed";
    check(bst.search(60)->name == "Renamed", "B6 update via list is visible through BST (no copy)");

    check(bst.remove(20) && bst.search(20) == nullptr && bst.size() == 7,
          "B7 delete LEAF node (20)");
    check(bst.remove(80) && bst.search(80) == nullptr && bst.search(90) != nullptr,
          "B8 delete node with ONE child (80 -> 90 moves up)");
    check(bst.remove(30) && bst.search(30) == nullptr && bst.search(40) != nullptr,
          "B9 delete node with ONE child (30 -> 40 moves up)");
    check(bst.remove(50) && bst.search(50) == nullptr && bst.search(60) != nullptr &&
          bst.search(70) != nullptr && bst.size() == 4,
          "B10 delete node with TWO children (root 50, successor 60)");
    check(!bst.remove(50), "B11 delete nonexistent key returns false");

    // root-only tree
    MemberBST single;
    single.insert(store.findById(70));
    check(single.size() == 1 && single.height() == 1, "B12 root-only BST");
    check(single.remove(70) && single.isEmpty(), "B13 delete root-only -> empty");

    std::cout << "  Inorder after deletions (expect 40 60 70 90):\n";
    bst.displayInorder();
}

// ----------------------------- Sorting -------------------------------
static void testSorting() {
    std::cout << "\n--- Insertion Sort ---\n";
    const Member* none[1];
    check(insertionSort(none, 0, SortKey::BY_NAME) == 0, "T1 sort empty array (0 comparisons)");

    Member a = makeMember(1, "omar", 20);
    Member b = makeMember(2, "Ali", 10);
    Member c = makeMember(3, "Sayed", 10);
    Member d = makeMember(4, "ali", 20);   // نفس اسم b بحروف صغيرة → اختبار الـ stability
    const Member* arr[] = {&a, &b, &c, &d};
    insertionSort(arr, 4, SortKey::BY_NAME);
    check(arr[0] == &b && arr[1] == &d && arr[2] == &a && arr[3] == &c,
          "T2 by name, case-insensitive and stable (Ali before ali)");

    const Member* arr2[] = {&a, &b, &c, &d};
    insertionSort(arr2, 4, SortKey::BY_CLUB_THEN_NAME);
    check(arr2[0] == &b && arr2[1] == &c && arr2[2] == &d && arr2[3] == &a,
          "T3 by club then name");

    const Member* sorted[] = {&b, &d, &a, &c};
    check(insertionSort(sorted, 4, SortKey::BY_NAME) == 3,
          "T4 already sorted input: n-1 = 3 comparisons (best case O(n))");
}

int main() {
    testStack();
    testQueue();
    testMemberList();
    testClubList();
    testBST();
    testSorting();
    std::cout << "\n==== Unit test summary: " << passed << " passed, "
              << failed << " failed ====\n";
    return failed == 0 ? 0 : 1;
}
