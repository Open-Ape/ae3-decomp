#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *p;
    s32 i;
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
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Layout inferred from the 32-byte stride and the active and ID loads. */
struct Entry {
    u8 active;
    u8 pad[11];
    s32 id;
    u8 gap[16];
};

extern "C" {
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_001E4BC4(void *, f32, f32, f32, f32, f32, u32);

void func_0038BA34(Entry *entries, s32 i, Vec4 v)
{
    Entry *entry = (Entry *)(((u32)i << 5) + (u32)entries);
    if (entry->active && (func_0037052C(entry->id) & 0xff)) {
        /* matching device: reload the ID after the lane references have been set up. */
        func_001E4BC4(func_003704E8(*(volatile s32 *)&entry->id), v[0], v[1], v[2], v[3], 0.0f, 0);
    }
}
}
