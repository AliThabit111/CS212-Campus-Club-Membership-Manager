// =====================================================================
// ApplicationQueue.cpp  -  تنفيذ الـ Circular Queue
// =====================================================================
#include "ApplicationQueue.h"
#include <iostream>
#include <iomanip>

// rearIndex بيبدأ عند آخر خانة، عشان أول enqueue يلف ويحط العنصر في خانة 0.
ApplicationQueue::ApplicationQueue()
    : frontIndex(0), rearIndex(MAX_PENDING_APPLICATIONS - 1), count(0) {}

bool ApplicationQueue::enqueue(const Application& application) {
    if (isFull()) {
        return false;                                   // Overflow
    }
    rearIndex = (rearIndex + 1) % MAX_PENDING_APPLICATIONS;   // اللف الدائري
    items[rearIndex] = application;
    ++count;
    return true;
}

bool ApplicationQueue::dequeue(Application& removed) {
    if (isEmpty()) {
        return false;                                   // Underflow
    }
    removed = items[frontIndex];
    frontIndex = (frontIndex + 1) % MAX_PENDING_APPLICATIONS;
    --count;
    return true;
}

bool ApplicationQueue::front(Application& result) const {
    if (isEmpty()) {
        return false;
    }
    result = items[frontIndex];
    return true;
}

// بنمشي على العناصر من الـ front بعدد count (مش على الـ array كلها)
bool ApplicationQueue::containsApplicant(int applicantId) const {
    for (int i = 0; i < count; ++i) {
        if (items[(frontIndex + i) % MAX_PENDING_APPLICATIONS].applicantId == applicantId) {
            return true;
        }
    }
    return false;
}

bool ApplicationQueue::containsClub(int clubId) const {
    for (int i = 0; i < count; ++i) {
        if (items[(frontIndex + i) % MAX_PENDING_APPLICATIONS].clubId == clubId) {
            return true;
        }
    }
    return false;
}

void ApplicationQueue::display() const {
    if (isEmpty()) {
        std::cout << "  (No pending applications.)\n";
        return;
    }
    printTableLine();
    std::cout << "  " << std::left << std::setw(6) << "Pos"
              << std::setw(9)  << "App No"
              << std::setw(12) << "Applicant"
              << std::setw(32) << "Name"
              << "Club" << "\n";
    printTableLine();
    for (int i = 0; i < count; ++i) {
        const Application& a = items[(frontIndex + i) % MAX_PENDING_APPLICATIONS];
        std::cout << "  " << std::left << std::setw(6) << (i + 1)
                  << std::setw(9)  << a.applicationNo
                  << std::setw(12) << a.applicantId
                  << std::setw(32) << a.name.substr(0, 31)
                  << a.clubId << (i == 0 ? "   <-- front" : "") << "\n";
    }
    std::cout << "  Pending: " << count << " / " << MAX_PENDING_APPLICATIONS << "\n";
}
