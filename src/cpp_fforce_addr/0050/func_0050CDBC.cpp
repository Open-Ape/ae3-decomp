/* matching device: -fforce-addr keeps the copied iterator and deque addresses in saved registers. */
#include "common.h"

extern "C" {
void func_0050D1F8(void *, void *) throw();
void func_0050CBB4(void *) throw();
void func_0050D21C(void *, void *, s32) throw();
void func_0036C308(void *) throw();
}

struct Cursor { s32 a, b, c, d; };
struct Deque {
    void **map;
    u32 count;
    Cursor start, finish;
};

struct B_0050CDBC {
    u8 pad4[8];
    Deque queue;

    virtual void key();
    virtual ~B_0050CDBC() throw();
};

B_0050CDBC::~B_0050CDBC() throw()
{
    Cursor first, last, begin, end;

    Deque *member = &queue;
    Cursor *src = &member->start;
    first.a = src->a;
    first.b = src->b;
    first.c = src->c;
    first.d = src->d;
    func_0050D1F8(&last, &member->finish);
    func_0050D1F8(&begin, &first);
    func_0050D1F8(&end, &last);
    func_0050D21C(&begin, &end, 0);
    func_0050CBB4(member);
    func_0036C308(this);
}
