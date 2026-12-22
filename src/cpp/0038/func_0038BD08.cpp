#include "common.h"
#include "m2c_ee_packed.h"

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const row;
    const s32 index;
    Lane(Vec4 *r, s32 i) : row(r), index(i) {}
    operator f32() const;
};

struct Vec4 {
    s128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(row->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* matching device: always_inline keeps the constant packs in the caller. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w) __attribute__((always_inline));
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Inferred from the 32-byte stride; the same panel as func_0038B5C0. */
struct DisplayEntry {
    u8 active;
    u8 pad[11];
    s32 handle;
    f32 x, y;
    u8 gap[8];
};
struct DisplayRow {
    s32 type, unk4, handle;
    f32 x, y;
    u8 pad[12];
};
struct DisplayPanel {
    s32 unk0;
    DisplayRow rows[1];
};

extern "C" {
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001E7510(void *, s128);
}

/* Moves the text of one active entry to an offset from the entry's own position. */
extern "C" void func_0038BD08(DisplayEntry *entries, s32 index, Vec4 offset)
{
    if (entries[index].active && (u8)func_0037052C(entries[index].handle)) {
        /* matching device: Y goes through the row array base, as in func_0038B5C0. */
        DisplayRow *rows = ((DisplayPanel *)entries)->rows;
        func_001E7510((void *)func_003704E8(entries[index].handle),
                      vec4(entries[index].x + offset[0], rows[index].y + offset[1], 1.0f, 1.0f));
    }
}
