// =====================================================================
// Sorting.h  -  Insertion Sort (R6)
//
// الخوارزمية المختارة: Insertion Sort (من منهج الكورس).
// بنستخدمها في "Sorted Member Report": ترتيب الأعضاء بالاسم أو بالنادي ثم الاسم.
// (الترتيب بالـ ID مش محتاج sort، الـ BST inorder بيطلعه مترتب جاهز.)
//
// ليه Insertion Sort؟
// - بسيطة وسهل نشرحها ونتتبعها بإيدينا في المناقشة.
// - Stable: الأعضاء اللي ليهم نفس المفتاح بيفضلوا بترتيبهم الأصلي.
//   (مهم في "نادي ثم اسم").
// - in-place: مش محتاجة array إضافية غير الـ array اللي بنرتبها.
// - عدد أعضاء نادي جامعي صغير (عشرات/مئات)، فالـ O(n^2) مقبولة عملياً.
//
// بنرتب array من pointers (مش نسخ من الأعضاء) عشان:
// 1) منغيرش ترتيب الـ Linked List الأصلية.  2) التبديل أرخص (pointer بس).
// =====================================================================
#ifndef SORTING_H
#define SORTING_H

#include "Records.h"

enum class SortKey { BY_NAME, BY_CLUB_THEN_NAME };

// بترتب الـ array تصاعدي حسب المفتاح وبترجع عدد المقارنات اللي اتعملت
// (بنعرضه في الـ report عشان نوضح الـ complexity عملياً).
// Best O(n) لو مترتبة أصلاً - Worst/Average O(n^2) - Space O(1)
long insertionSort(const Member** array, int n, SortKey key);

// true لو a لازم ييجي قبل b
bool comesBefore(const Member& a, const Member& b, SortKey key);

#endif
