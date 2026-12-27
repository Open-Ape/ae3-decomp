/* matching device: -fforce-addr keeps the copied iterator and deque addresses in saved registers. */
#include "common.h"

extern "C" {
void _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(void *, void *) throw();
void _ZNSt11_Deque_baseISsSaISsEED2Ev(void *) throw();
void deque_destroyRange_String(void *, void *, s32) throw();
}

struct Cursor { s32 a, b, c, d; };
struct Deque {
    void **map;
    u32 count;
    Cursor start, finish;
};

struct RemoteConnection {
    u8 pad4[12];
    Deque queue;

    virtual void key();
    virtual ~RemoteConnection() throw();
};

RemoteConnection::~RemoteConnection() throw()
{
    Cursor first, last, begin, end;

    Deque *member = &queue;
    Cursor *src = &member->start;
    first.a = src->a;
    first.b = src->b;
    first.c = src->c;
    first.d = src->d;
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(&last, &member->finish);
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(&begin, &first);
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(&end, &last);
    deque_destroyRange_String(&begin, &end, 0);
    _ZNSt11_Deque_baseISsSaISsEED2Ev(member);
}
