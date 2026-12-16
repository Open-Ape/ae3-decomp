#include "common.h"
#include "m2c_ee_packed.h"

extern u8 D_006A3378[];
typedef struct {
    void *table;
    u8 pad[12];
    s128 x;
    s32 flag;
    u8 pad2[12];
    s128 y, z;
} Object;

void func_00443490(Object *self)
{
    /* matching device: share the scalar zero with both packed halves */
    register s32 scalar asm("$13") = 0;
    s128 half, zero;
    __asm__("" : "+r"(scalar));
    half = m2c_ee_ppacw_bits(scalar, scalar);
    zero = m2c_ee_ppacw(half, half);
    self->table = D_006A3378;
    self->x = zero;
    self->flag = scalar;
    self->y = zero;
    self->z = zero;
}
