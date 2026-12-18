#include "common.h"

struct Vec4;
extern "C" f32 func_0044BD5C(s128, s32);
extern "C" s128 func_0044BD80(s128, s32, f32);
/* matching device: inline the indexed component access through a temporary reference. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *v, s32 n) : p(v), i(n) {}
    operator f32() const;
    void operator=(f32 f);
};

struct Vec4 {
    s128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const { return func_0044BD5C(p->q, i); }
inline void ElemRef::operator=(f32 f) { p->q = func_0044BD80(p->q, i, f); }

/* The group layout and point offset follow the two component accesses. */
struct Item {
    u8 pad[0x20];
    Vec4 point;
};

struct Group {
    Item **first, **last;
    u8 padding[4];
    void *context;
    s128 value;
};

extern "C" void func_0026C180(Item *, s128);
extern "C" void func_0026BF30(Item *, s128);
extern "C" s32 func_003BAAC0(void *, Vec4 *, Vec4 *, f32);

extern "C" void func_0026C71C(Group *self, void *context, s128 value)
{
    Item **p = self->first;
    /* matching device: copy the iterator into t5 on entry and on each back edge. */
    register Item **at asm("t5") = p;
    while (p != self->last) {
        Vec4 position = (*at)->point;
        Vec4 out;
        position[3] = 1.0f;
        if (func_003BAAC0(context, &position, &out, (*p)->point[3]) == 0) {
            /* matching device: keep both outgoing vectors in the same branch delay slot. */
            __asm__ volatile("");
            func_0026C180(*p, value);
        } else {
            func_0026BF30(*p, value);
        }
        ++p;
        at = p;
    }
    /* matching device: restore the context to t4 for the final store. */
    register void *held asm("t4") = context;
    /* matching device: finish the context move before storing the vector. */
    asm("" : "+r"(held));
    self->context = held;
    self->value = value;
}
