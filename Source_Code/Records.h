// =====================================================================
// Records.h
// الملف ده فيه "شكل البيانات" بس (السجلات): العضو، النادي، طلب العضوية.
// مفيش هنا أي data structure، الـ structures في ملفاتها المستقلة.
// =====================================================================
#ifndef RECORDS_H
#define RECORDS_H

#include <string>

// ---------------------------------------------------------------------
// حدود الإدخال (validation limits) - متجمعة في مكان واحد عشان لو حبينا
// نغيرها نغيرها من هنا بس.
// ---------------------------------------------------------------------
const int MIN_MEMBER_ID   = 1;
const int MAX_MEMBER_ID   = 999999999;   // 9 أرقام زي الـ University ID
const int MIN_CLUB_ID     = 1;
const int MAX_CLUB_ID     = 9999;
const int MIN_CAPACITY    = 1;
const int MAX_CAPACITY    = 500;
const int MAX_NAME_LENGTH = 40;

// ---------------------------------------------------------------------
// دور العضو جوه النادي. enum class عشان الأنواع متتلخبطش مع int عادي.
// ---------------------------------------------------------------------
enum class Role { MEMBER = 1, OFFICER = 2, TREASURER = 3, PRESIDENT = 4 };

// حالة العضوية: نشط أو موقوف.
enum class Status { ACTIVE = 1, SUSPENDED = 2 };

// تحويل الـ enum لنص عشان نطبعه في الجداول.
std::string roleToString(Role role);
std::string statusToString(Status status);

// تحويل رقم من المنيو لـ enum (المستخدم بيدخل 1..4).
Role   roleFromNumber(int number);     // الرقم لازم يكون اتعمله validation قبلها
Status statusFromNumber(int number);

// ---------------------------------------------------------------------
// Member: سجل العضو. ده الـ record الأساسي اللي متخزن في الـ Linked List.
// الـ BST مش بيخزن نسخة منه، بيخزن pointer عليه بس.
// ---------------------------------------------------------------------
struct Member {
    int         id;       // الـ ID الفريد (ده الـ key بتاع الـ BST)
    std::string name;
    int         clubId;   // النادي اللي العضو تبعه
    Role        role;
    Status      status;

    Member();
    Member(int id, const std::string& name, int clubId, Role role, Status status);
};

// ---------------------------------------------------------------------
// Club: سجل النادي. متخزن في Linked List تانية (ClubList).
// memberCount بيتحدث تلقائي مع كل إضافة/حذف عضو عشان نتحكم في السعة.
// ---------------------------------------------------------------------
struct Club {
    int         id;
    std::string name;
    int         capacity;     // أقصى عدد أعضاء
    int         memberCount;  // العدد الحالي

    Club();
    Club(int id, const std::string& name, int capacity);
    bool isFull() const { return memberCount >= capacity; }
};

// ---------------------------------------------------------------------
// Application: طلب عضوية مستني في الـ Queue.
// لما الطلب يتقبل بيتحول لـ Member جديد.
// ---------------------------------------------------------------------
struct Application {
    int         applicationNo;  // رقم الطلب (بيزيد تلقائي)
    int         applicantId;    // الـ ID اللي الطالب هياخده لو اتقبل
    std::string name;
    int         clubId;

    Application();
    Application(int applicationNo, int applicantId, const std::string& name, int clubId);
};

// ---------------------------------------------------------------------
// دوال طباعة مشتركة: كل الجداول في البرنامج بتستخدمها عشان الشكل يبقى موحد.
// ---------------------------------------------------------------------
void printMemberTableHeader();
void printMemberRow(const Member& member);
void printTableLine();

#endif
