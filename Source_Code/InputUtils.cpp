// =====================================================================
// InputUtils.cpp  -  تنفيذ قراءة المدخلات بأمان
// =====================================================================
#include "InputUtils.h"
#include <iostream>
#include <cctype>

std::string trim(const std::string& text) {
    std::string::size_type start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    std::string::size_type end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}

// تحليل يدوي: علامة سالب اختيارية وبعدها أرقام بس.
// بنحدد الطول بـ 10 أرقام عشان الرقم ميعملش overflow في long long.
bool parseInt(const std::string& text, long long& value) {
    if (text.empty()) {
        return false;
    }
    std::string::size_type i = 0;
    bool negative = false;
    if (text[0] == '-' || text[0] == '+') {
        negative = (text[0] == '-');
        i = 1;
    }
    if (i >= text.size() || text.size() - i > 10) {
        return false;
    }
    long long number = 0;
    for (; i < text.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
            return false;   // فيه حرف مش رقم
        }
        number = number * 10 + (text[i] - '0');
    }
    value = negative ? -number : number;
    return true;
}

bool readInt(const std::string& prompt, int minValue, int maxValue, int& result) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;                      // EOF → نقفل بأمان
        }
        long long value = 0;
        if (!parseInt(trim(line), value)) {
            std::cout << "  [!] Invalid input: please enter a whole number.\n";
            continue;
        }
        if (value < minValue || value > maxValue) {
            std::cout << "  [!] Out of range: enter a number between "
                      << minValue << " and " << maxValue << ".\n";
            continue;
        }
        result = static_cast<int>(value);
        return true;
    }
}

bool readText(const std::string& prompt, int maxLength, std::string& result) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        line = trim(line);
        if (line.empty()) {
            std::cout << "  [!] This field cannot be empty.\n";
            continue;
        }
        if (static_cast<int>(line.size()) > maxLength) {
            std::cout << "  [!] Too long: maximum " << maxLength << " characters.\n";
            continue;
        }
        result = line;
        return true;
    }
}

bool readYesNo(const std::string& prompt, bool& result) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        line = trim(line);
        if (line == "y" || line == "Y") { result = true;  return true; }
        if (line == "n" || line == "N") { result = false; return true; }
        std::cout << "  [!] Please answer y or n.\n";
    }
}
