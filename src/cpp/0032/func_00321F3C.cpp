#include "common.h"

/* The vector stride and the two table stores suggest a destructor. */
struct Elem { u8 data[256]; ~Elem() {} };
/* matching device: inline destruction keeps the 256-byte iterator stride. */
template <class T> inline void destroy(T *p) { p->~T(); }
struct Iter {
    Elem *cur;
    explicit Iter(Elem *const &p) : cur(p) {}
    Elem &operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
    Elem *const &base() const { return cur; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }
struct Vec { Elem *start, *finish, *limit; };
struct Obj { void *vt; u8 pad[0x54]; u8 f58[1]; };
extern "C" {
extern Vec D_00697060;
extern char D_006B1A98[];
extern char D_006A2E98[];
int func_003216BC(void);
/* The call also passes the address of the field at 0x58 in a1. */
void func_0020B784(void *, void *);
}

extern "C" void func_00321F3C(Obj *self)
{
    self->vt = D_006B1A98;
    if (func_003216BC())
        func_0020B784((void *)func_003216BC(), self->f58);
    Vec *v = &D_00697060;
    Elem *start = v->start;
    Elem *end = v->finish;
    Iter first(start);
    /* matching device: give the original iterator its own stack slot. */
    asm("" : "+m"(first));
    Iter last(v->finish);
    Iter current(start);
    for (; current != last; ++current)
        destroy(&*current);
    /* matching device: keep the original iterator live across the loop. */
    asm("" : : "m"(first));
    s32 n = end - start;
    v->finish -= n;
    self->vt = D_006A2E98;
}
