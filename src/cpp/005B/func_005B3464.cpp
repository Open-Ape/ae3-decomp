#include "common.h"

struct Iterator { void *cur, *first, *last, **node; };
struct Deque { void **map; u32 count; Iterator start, finish; };
extern "C" {
void func_004A04B4(Iterator *, const Iterator *);
void func_004A04D8(Deque *);
void func_005B3744(Iterator *, Iterator *, int);
extern u8 D_006B3DF0[];
}
struct B_005B3464 {
    u8 pad[12];
    Deque left, right;
    virtual void key();
    virtual ~B_005B3464();
};

B_005B3464::~B_005B3464()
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
    func_004A04B4(saved, &right.finish);
    func_004A04B4(begin, tmp);
    func_004A04B4(end, saved);
    func_005B3744(begin, end, 0);
    func_004A04D8(second);
    *(void **)this = D_006B3DF0;
    func_004A04B4(end, &left.start);
    func_004A04B4(begin, &left.finish);
    func_004A04B4(saved, end);
    func_004A04B4(tmp, begin);
    func_005B3744(saved, tmp, 0);
    func_004A04D8(first);
}
