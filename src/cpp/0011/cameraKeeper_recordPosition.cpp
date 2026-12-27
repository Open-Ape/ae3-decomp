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

/* matching device: inline the lane selection so each shift has an immediate index. */
inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: retain the three delay instructions before the lane shift. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: extract the low word without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* The stores select X and Z in a 24-byte record. The row count is unknown. */
struct Point {
    f32 x, z;
    u8 pad[16];
};

struct Table {
    u8 pad[0x44];
    Point *rows[];
};

/* Stores the place of the film camera for one frame of a track; the height is not kept, it is always 8 units. */
extern "C" void cameraKeeper_recordPosition(Table *self, s32 row, s32 column, u128 value)
{
    Vec4 pos;
    pos.q = value;
    /* matching device: keep the row in t4 and accumulate the byte offset in a2. */
    register Point *base asm("t4") = self->rows[row];
    u32 off = column * sizeof(Point);

    Point *p = (Point *)(off + (u32)base);
    p->x = pos[0];
    p->z = pos[2];
}
