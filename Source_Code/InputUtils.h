// =====================================================================
// InputUtils.h  -  قراءة وتحقق المدخلات (R8)
//
// كل قراءة بتتم سطر كامل بـ getline، وبعدين بنحلل النص بنفسنا.
// كده لو المستخدم كتب "abc" أو "12x" مكان رقم البرنامج مش هيقع ولا
// يدخل في loop لا نهائي، بيطلب منه يدخل تاني.
//
// الدوال بترجع false بس لو الـ input خلص خالص (EOF)، وساعتها البرنامج
// بيقفل بشكل آمن.
// =====================================================================
#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H

#include <string>

// بتقرا رقم صحيح بين min و max (شاملين). بتعيد السؤال لحد ما الإدخال يبقى صح.
bool readInt(const std::string& prompt, int minValue, int maxValue, int& result);

// بتقرا نص مش فاضي (بعد حذف المسافات من الأول والآخر) وطوله <= maxLength.
bool readText(const std::string& prompt, int maxLength, std::string& result);

// بتقرا y/n
bool readYesNo(const std::string& prompt, bool& result);

// بتشيل المسافات من أول وآخر النص
std::string trim(const std::string& text);

// بتحاول تحول النص لرقم. false لو فيه حروف أو الرقم كبير جداً.
bool parseInt(const std::string& text, long long& value);

#endif
