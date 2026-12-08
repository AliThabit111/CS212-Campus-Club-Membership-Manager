// =====================================================================
// Sorting.cpp  -  تنفيذ Insertion Sort
// =====================================================================
#include "Sorting.h"
#include <cctype>

// مقارنة أسماء من غير ما نفرق بين capital و small.
// بترجع سالب لو a < b، صفر لو متساويين، موجب لو a > b.
static int compareNamesIgnoreCase(const std::string& a, const std::string& b) {
    std::string::size_type i = 0;
    while (i < a.size() && i < b.size()) {
        const int ca = std::tolower(static_cast<unsigned char>(a[i]));
        const int cb = std::tolower(static_cast<unsigned char>(b[i]));
        if (ca != cb) {
            return ca - cb;
        }
        ++i;
    }
    // لو واحد بادئة للتاني، الأقصر ييجي الأول
    return static_cast<int>(a.size()) - static_cast<int>(b.size());
}

bool comesBefore(const Member& a, const Member& b, SortKey key) {
    if (key == SortKey::BY_CLUB_THEN_NAME && a.clubId != b.clubId) {
        return a.clubId < b.clubId;
    }
    return compareNamesIgnoreCase(a.name, b.name) < 0;
}

// الفكرة: الجزء الشمال من الـ array (من 0 لـ i-1) دايماً مترتب.
// بناخد العنصر رقم i (current) ونزحزح أي عنصر أكبر منه خطوة لليمين،
// لحد ما نلاقي مكانه الصح ونحطه فيه.
long insertionSort(const Member** array, int n, SortKey key) {
    long comparisons = 0;
    for (int i = 1; i < n; ++i) {
        const Member* current = array[i];
        int j = i - 1;
        while (j >= 0) {
            ++comparisons;
            // لو current لازم ييجي قبل array[j] → نزحزح array[j] لليمين
            // (بنستخدم "قبل" بشكل صارم، فالمتساويين مبيتبدلوش = Stable)
            if (comesBefore(*current, *array[j], key)) {
                array[j + 1] = array[j];
                --j;
            } else {
                break;
            }
        }
        array[j + 1] = current;
    }
    return comparisons;
}
