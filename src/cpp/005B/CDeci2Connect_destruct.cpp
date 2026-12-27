#include "common.h"

struct Iterator { void *cur, *first, *last, **node; };
struct Deque { void **map; u32 count; Iterator start, finish; };
extern "C" {
void _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(Iterator *, const Iterator *);
void _ZNSt11_Deque_baseISsSaISsEED2Ev(Deque *);
void deque_destroyRange_String(Iterator *, Iterator *, int);
extern u8 RemoteConnection_vtable[];
}
struct CDeci2Connect {
    u8 pad[12];
    Deque left, right;
    virtual void key();
    virtual ~CDeci2Connect();
};

CDeci2Connect::~CDeci2Connect()
{
    Iterator tmp[4];
    Iterator *end = tmp + 3;
    Iterator *begin = tmp + 2;
    Iterator *saved = tmp + 1;
    Deque *second = &right;
    Deque *first = &left;
    tmp[0].cur = right.start.cur;
    tmp[0].first = right.start.first;
    tmp[0].last = right.start.last;
    tmp[0].node = right.start.node;
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(saved, &right.finish);
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(begin, tmp);
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(end, saved);
    deque_destroyRange_String(begin, end, 0);
    _ZNSt11_Deque_baseISsSaISsEED2Ev(second);
    *(void **)this = RemoteConnection_vtable;
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(end, &left.start);
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(begin, &left.finish);
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(saved, end);
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(tmp, begin);
    deque_destroyRange_String(saved, tmp, 0);
    _ZNSt11_Deque_baseISsSaISsEED2Ev(first);
}
