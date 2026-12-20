#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* State layout inferred from the target, enable byte and position lookup. */
struct State {
    void *target;
    u8 pad[4];
    f32 value;
    u8 enabled;
    u8 padD[3];
    s32 id;
};

extern "C" {
extern void *D_006A3318;
void func_0038D9CC(void *, s32);
void func_0038EFC8(void *, f32);
Vec4 func_002ABF5C(void *, s32);
void func_0038EBB8(void *, f32, f32);
f32 func_002ABCB4(void *);
void func_0038DBF8(void *, f32, s32);
}

extern "C" void func_002B301C(State *self)
{
    if (self->enabled) {
        func_0038D9CC(self->target, 8);
        func_0038EFC8(self->target, self->value);
        Vec4 pos = func_002ABF5C(D_006A3318, self->id);
        func_0038EBB8(self->target, pos[0] - 0.5f, pos[1] - 0.5f);
        func_0038DBF8(self->target, func_002ABCB4(D_006A3318), 0);
    }
}
