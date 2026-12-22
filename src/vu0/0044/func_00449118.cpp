/* matching device: built with -mvu0-use-vf1-vf31 like the neighbouring boss functions. */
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
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};
inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Inferred from the state change and the saved previous state. */
struct Boss {
#ifndef VERSION_SCPS_15096
    u8 pad[0x10];
#endif
    u8 states[0x58];
    s32 previous;
#ifdef VERSION_SCPS_15096
    u8 gap6C[0x20D4];
#else
    u8 gap6C[0x20F4];
#endif
    s32 resume, count;
};

extern "C" {
extern u8 D_00698E48[];
void func_001043E8(void *, s32, s32);
s32 func_001044D0();
s32 func_00105C74(s32, s32, f32);
u128 func_00108830();
s32 func_0036F508(void *, s32, s32);
}

/* True while the player is above 50 and both cell indices are odd. */
static inline bool Open()
{
    Vec4 player = func_00108830();
    s32 x = func_00105C74(func_001044D0(), 0, player[0]);
    s32 z = func_00105C74(func_001044D0(), 1, player[2]);
    bool openX = x & 1;
    bool openZ = z & 1;
    if (player[1] > 50.0f && openX && openZ)
        return true;
    return false;
}

/* Save the previous state and a random count, then enter state 11. */
extern "C" void func_00449118(Boss *p)
{
    if (Open()) {
        s32 count = func_0036F508(D_00698E48, 1, 3);
        p->resume = p->previous;
        p->count = count;
        func_001043E8(p->states, 11, 1);
    }
}
