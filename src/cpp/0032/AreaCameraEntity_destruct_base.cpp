#include "game/entity/AreaCameraEntity.h"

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
extern "C" {
extern Vec D_00697060;
extern char AreaCameraEntity_vtable[];
extern char Entity_vtable[];
int func_003216BC(void);
/* The call also passes the address of the field at 0x58 in a1. */
void func_0020B784(void *, void *);
}

extern "C" void AreaCameraEntity_destruct_base(AreaCameraEntity *self)
{
    *(void **)self = AreaCameraEntity_vtable;
    if (func_003216BC())
        func_0020B784((void *)func_003216BC(), &self->link);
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
    *(void **)self = Entity_vtable;
}
