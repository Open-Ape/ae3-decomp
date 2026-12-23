/* matching device: limit the pending list to nine to separate the key and range loads. */
#include "common.h"

struct Owner;
struct Pair { int a, b; };
struct State {
    void *vtable;
    s128 key;
    Owner *target;
    int count;
    bool f28, f29, f2A;
    Pair range;
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_00711090;
extern const Pair D_007110A0;
extern char D_006B37C0[];
}

extern "C" s32 func_00351218(State *);
/* Creates the first state and starts it. The caller does not look at the next state that the start returns. */
extern "C" void func_0033F160(u8 *self, Owner *owner)
{
    State *p = (State *)_Znwj(0x40);
    p->count = 0;
    p->f28 = true;
    p->f29 = false;
    p->f2A = false;
    s128 key = D_00711090;
    /* matching device: preserve the flag stores before the key copy. */
    asm("" : "+r"(key) : : "memory");
    p->key = key;
    p->target = owner;
    int first = D_007110A0.a;
    /* matching device: place the key store between the two range loads. */
    asm("" : "+m"(p->key) : "r"(first));
    /* matching device: reuse the range address register for the second word. */
    register int second asm("t5") = D_007110A0.b;
    /* matching device: store the new pointer between the two halves of the table address in t7. */
    register char *table asm("t7");
    asm("lui %0,%%hi(%3)\n\tsw %2,%1\n\taddiu %0,%0,%%lo(%3)"
        : "=&r"(table), "=m"(*(State **)(self + 0x44))
        : "r"(p), "i"(D_006B37C0) : "memory");
    p->vtable = table;
    p->range.a = first;
    p->range.b = second;
    /* matching device: keep the last load or call in a separate scheduling region. */
    while (0) {}
    func_00351218(p);
}
