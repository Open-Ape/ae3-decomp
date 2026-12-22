#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: the constant vector register (0, 0, 0, 1). */
register Vec vz asm("vf0");

struct Matrix {
    u128 rows[4];
};

/* Partial layout: the probe and its position. */
struct Prober {
    struct Table {
        void *slots[3];
        s32 (*probe)(Prober *, u128, Matrix *);
    } *table;
    u8 pad04[0x2C];
    Vec position;
};

extern "C" {
extern s8 D_0073B870;
extern u128 D_0073B880[6];
extern const u128 D_006E8B70, D_006E8B80, D_006E8B90, D_006E8BA0, D_006E8BB0, D_006E8BC0;
void func_00441F40(Matrix *);
f32 func_004748AC(Vec, Vec);
}

/* Returns the nearest of up to six probed target positions, or a point 10 units above the prober. */
extern "C" u128 func_00235940(Prober *self, u128 point)
{
    if (!D_0073B870) {
        D_0073B880[0] = D_006E8B70;
        D_0073B880[1] = D_006E8B80;
        D_0073B880[2] = D_006E8B90;
        D_0073B880[3] = D_006E8BA0;
        D_0073B880[4] = D_006E8BB0;
        D_0073B880[5] = D_006E8BC0;
        /* matching device: the guard is stored after the whole table. */
        *(volatile s8 *)&D_0073B870 = 1;
    }
    Vec up;
    /* matching device: the vector starts undefined and is filled one part at a time. */
    asm("" : "=j"(up));
    up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    up = __builtin_mips5900_vmulf(15, up, 10.0f, up);
    u128 best = (u128)__builtin_mips5900_vadd(15, self->position, up, up);
    f32 nearest = 3.40282347e+38f;
    for (u32 i = 0; i < 6; i++) {
        Matrix hit;
        func_00441F40(&hit);
        if (!(u8)self->table->probe(self, D_0073B880[i], &hit))
            break;
        u128 position = hit.rows[3];
        Vec delta = __builtin_mips5900_vsub(15, (Vec)point, (Vec)position, delta);
        f32 distance = __builtin_sqrtf(func_004748AC(delta, delta));
        if (distance < nearest) {
            nearest = distance;
            best = position;
        }
    }
    return best;
}
