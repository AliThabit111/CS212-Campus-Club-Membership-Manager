// =====================================================================
// ApplicationQueue.h  -  Queue (R3) - Circular Array بسعة ثابتة
//
// الدور: طلبات العضوية بتستنى هنا بالترتيب. اللي قدم الأول يتراجع الأول
// (FIFO) - ده العدل في مراجعة الطلبات.
//
// ليه Circular Array؟
// - الـ front والـ rear بيلفوا على الـ array بالـ modulo (%)، فمفيش
//   مكان بيضيع بعد الـ dequeue، وكل العمليات O(1).
// - السعة الثابتة بتخلينا نختبر حالة "Queue Full" (مطلوبة في R8).
// =====================================================================
#ifndef APPLICATION_QUEUE_H
#define APPLICATION_QUEUE_H

#include "Records.h"

const int MAX_PENDING_APPLICATIONS = 10;   // سعة الـ Queue

class ApplicationQueue {
private:
    Application items[MAX_PENDING_APPLICATIONS];
    int frontIndex;   // مكان أول عنصر
    int rearIndex;    // مكان آخر عنصر
    int count;

public:
    ApplicationQueue();

    bool enqueue(const Application& application);  // false لو مليانة. O(1)
    bool dequeue(Application& removed);            // false لو فاضية. O(1)
    bool front(Application& result) const;         // بيبص على الأول من غير ما يشيله. O(1)

    bool isEmpty() const { return count == 0; }
    bool isFull() const  { return count == MAX_PENDING_APPLICATIONS; }
    int  size() const    { return count; }
    int  capacity() const { return MAX_PENDING_APPLICATIONS; }

    // بحث خطي جوه الـ Queue (من غير ما نغير ترتيبها). O(n)
    bool containsApplicant(int applicantId) const;  // عشان نمنع طلبين لنفس الـ ID
    bool containsClub(int clubId) const;            // عشان نمنع حذف نادي عليه طلبات

    void display() const;   // من الأول للآخر. O(n)
};

#endif
