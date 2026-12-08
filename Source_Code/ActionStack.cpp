// =====================================================================
// ActionStack.cpp  -  تنفيذ الـ Stack بالـ linked nodes
// =====================================================================
#include "ActionStack.h"
#include <iostream>
#include <sstream>

std::string actionTypeToString(ActionType type) {
    switch (type) {
        case ActionType::ADD_MEMBER:    return "ADD_MEMBER";
        case ActionType::REMOVE_MEMBER: return "REMOVE_MEMBER";
        case ActionType::UPDATE_NAME:   return "UPDATE_NAME";
        case ActionType::CHANGE_STATUS: return "CHANGE_STATUS";
        case ActionType::CHANGE_ROLE:   return "CHANGE_ROLE";
        case ActionType::CHANGE_ID:     return "CHANGE_ID";
    }
    return "UNKNOWN";
}

// ---------------------------- ActionRecord ---------------------------
ActionRecord::ActionRecord()
    : actionNo(0), type(ActionType::ADD_MEMBER), fromApplication(false) {}

ActionRecord::ActionRecord(int actionNo, ActionType type, const Member& before,
                           const Member& after, bool fromApplication)
    : actionNo(actionNo), type(type), before(before), after(after),
      fromApplication(fromApplication) {}

// بنبني جملة توضح إيه اللي حصل (بنستخدم ostringstream عشان نجمع أرقام ونصوص)
std::string ActionRecord::describe() const {
    std::ostringstream out;
    out << "#" << actionNo << " " << actionTypeToString(type) << ": ";
    switch (type) {
        case ActionType::ADD_MEMBER:
            out << "added " << after.id << " (" << after.name << ") to club "
                << after.clubId << (fromApplication ? " [approved application]" : "");
            break;
        case ActionType::REMOVE_MEMBER:
            out << "removed " << before.id << " (" << before.name << ") from club "
                << before.clubId;
            break;
        case ActionType::UPDATE_NAME:
            out << "member " << after.id << " name '" << before.name
                << "' -> '" << after.name << "'";
            break;
        case ActionType::CHANGE_STATUS:
            out << "member " << after.id << " status " << statusToString(before.status)
                << " -> " << statusToString(after.status);
            break;
        case ActionType::CHANGE_ROLE:
            out << "member " << after.id << " role " << roleToString(before.role)
                << " -> " << roleToString(after.role);
            break;
        case ActionType::CHANGE_ID:
            out << "member ID " << before.id << " -> " << after.id
                << " (" << after.name << ")";
            break;
    }
    return out.str();
}

// ----------------------------- ActionStack ---------------------------
ActionStack::ActionStack() : topNode(nullptr), count(0) {}

ActionStack::~ActionStack() {
    clear();
}

void ActionStack::clear() {
    while (topNode != nullptr) {
        Node* below = topNode->next;
        delete topNode;
        topNode = below;
    }
    count = 0;
}

// الـ node الجديدة بتبقى هي الـ top، والـ next بتاعها هو الـ top القديم.
void ActionStack::push(const ActionRecord& record) {
    topNode = new Node(record, topNode);
    ++count;
}

bool ActionStack::pop(ActionRecord& removed) {
    if (topNode == nullptr) {
        return false;                 // Stack Underflow
    }
    removed = topNode->record;        // ننسخ البيانات قبل المسح
    Node* oldTop = topNode;
    topNode = topNode->next;
    delete oldTop;
    --count;
    return true;
}

bool ActionStack::peek(ActionRecord& result) const {
    if (topNode == nullptr) {
        return false;
    }
    result = topNode->record;
    return true;
}

void ActionStack::display(int maxItems) const {
    if (topNode == nullptr) {
        std::cout << "  (No membership changes recorded.)\n";
        return;
    }
    int shown = 0;
    for (const Node* current = topNode; current != nullptr && shown < maxItems;
         current = current->next) {
        std::cout << "  " << (shown == 0 ? "TOP -> " : "       ")
                  << current->record.describe() << "\n";
        ++shown;
    }
    if (count > shown) {
        std::cout << "  ... and " << (count - shown) << " older change(s).\n";
    }
    std::cout << "  Total changes in history: " << count << "\n";
}
