#include "common.h"
#include "mmi.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register v4sf vz asm("vf0");

typedef struct { u8 pad[0x1C]; void *obj; u8 gap[0x10]; u128 point; } Object;
s32 func_00267F8C(void *, void *);

s32 func_00275F78(Object *self, v4sf *m)
{
    v4sf row;
    v4sf rows[4];
    /* matching device: use one packed point for the transfer to vf5 and the origin test. */
    register u128 point asm("t7") = self->point;
    register v4sf p asm("vf5");
    asm("" : "+r"(point), "=j"(p));
    asm("qmtc2.ni %1,%0" : "=j"(p), "+r"(point));
    v4sf t;

    if (EQ128(point, (u128)vz))
        return func_00267F8C(self->obj, m);

    row = m[1];
    rows[0] = m[0];
    rows[1] = row;
    rows[2] = m[2];
    t = __builtin_mips5900_vmulbc(15, rows[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, rows[1], p, 2, t);
    row = rows[2];
    t = __builtin_mips5900_vmaddbc(15, t, row, p, 4, t);
    rows[3] = __builtin_mips5900_vmaddbc(15, t, m[3], p, 8, rows[3]);
    return func_00267F8C(self->obj, rows);
}
