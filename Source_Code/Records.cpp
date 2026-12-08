// =====================================================================
// Records.cpp
// تنفيذ الـ constructors ودوال التحويل بتاعة السجلات.
// =====================================================================
#include "Records.h"
#include <iostream>
#include <iomanip>

// ---------------- دوال الطباعة ----------------
void printTableLine() {
    std::cout << "  " << std::string(78, '-') << "\n";
}

void printMemberTableHeader() {
    printTableLine();
    std::cout << "  " << std::left
              << std::setw(11) << "ID"
              << std::setw(MAX_NAME_LENGTH - 8) << "Name"
              << std::setw(7)  << "Club"
              << std::setw(12) << "Role"
              << std::setw(10) << "Status" << "\n";
    printTableLine();
}

void printMemberRow(const Member& member) {
    std::cout << "  " << std::left
              << std::setw(11) << member.id
              << std::setw(MAX_NAME_LENGTH - 8) << member.name.substr(0, MAX_NAME_LENGTH - 9)
              << std::setw(7)  << member.clubId
              << std::setw(12) << roleToString(member.role)
              << std::setw(10) << statusToString(member.status) << "\n";
}

std::string roleToString(Role role) {
    switch (role) {
        case Role::MEMBER:    return "Member";
        case Role::OFFICER:   return "Officer";
        case Role::TREASURER: return "Treasurer";
        case Role::PRESIDENT: return "President";
    }
    return "Unknown";
}

std::string statusToString(Status status) {
    switch (status) {
        case Status::ACTIVE:    return "Active";
        case Status::SUSPENDED: return "Suspended";
    }
    return "Unknown";
}

// الدالة دي بتفترض إن الرقم اتعمله validation (1..4) في الـ menu.
Role roleFromNumber(int number) {
    switch (number) {
        case 2:  return Role::OFFICER;
        case 3:  return Role::TREASURER;
        case 4:  return Role::PRESIDENT;
        default: return Role::MEMBER;
    }
}

Status statusFromNumber(int number) {
    return (number == 2) ? Status::SUSPENDED : Status::ACTIVE;
}

// ---------------- Member ----------------
Member::Member()
    : id(0), name(""), clubId(0), role(Role::MEMBER), status(Status::ACTIVE) {}

Member::Member(int id, const std::string& name, int clubId, Role role, Status status)
    : id(id), name(name), clubId(clubId), role(role), status(status) {}

// ---------------- Club ----------------
Club::Club() : id(0), name(""), capacity(0), memberCount(0) {}

Club::Club(int id, const std::string& name, int capacity)
    : id(id), name(name), capacity(capacity), memberCount(0) {}

// ---------------- Application ----------------
Application::Application() : applicationNo(0), applicantId(0), name(""), clubId(0) {}

Application::Application(int applicationNo, int applicantId,
                         const std::string& name, int clubId)
    : applicationNo(applicationNo), applicantId(applicantId), name(name), clubId(clubId) {}
