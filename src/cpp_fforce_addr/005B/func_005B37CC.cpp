/* matching device: -fforce-addr keeps the copied iterator and deque addresses in saved registers. */
#include "common.h"

extern "C" {
void func_004A04B4(void *, void *) throw();
void func_004A04D8(void *) throw();
void func_005B3744(void *, void *, s32) throw();
}

struct Cursor { s32 a, b, c, d; };
struct Deque {
    void **map;
    u32 count;
    Cursor start, finish;
};

struct B_005B37CC {
    u8 pad4[12];
    Deque queue;

    virtual void key();
    virtual ~B_005B37CC() throw();
};

B_005B37CC::~B_005B37CC() throw()
{
    Cursor first, last, begin, end;

    Deque *member = &queue;
    Cursor *src = &member->start;
    first.a = src->a;
    first.b = src->b;
    first.c = src->c;
    first.d = src->d;
    func_004A04B4(&last, &member->finish);
    func_004A04B4(&begin, &first);
    func_004A04B4(&end, &last);
    func_005B3744(&begin, &end, 0);
    func_004A04D8(member);
}
