// Stores X, Y and Z of a position in a 24-byte record of a table row. cameraKeeper_recordPosition fills the first two fields of the
// same record. The row count is unknown.
#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    s128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    s128 t;
    /* matching device: retain the three delay instructions before the lane shift. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: extract the low word without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Record {
    f32 field0, field4;
    f32 x, y, z;
    u8 pad14[4];
};

struct Table {
    u8 pad00[0x44];
    Record *rows[1];
};

extern "C" void cameraKeeper_recordTarget(Table *self, s32 row, s32 column, Vec4 pos)
{
    self->rows[row][column].x = pos[0];
    self->rows[row][column].y = pos[1];
    self->rows[row][column].z = pos[2];
}
