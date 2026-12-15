#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

u128 func_00108830(void);

typedef struct {
    u8 pad0[0x30];
    u128 f30;
    u128 f40;
    u8 pad50[0x50];
    u128 fA0;
    u128 fB0;
} Obj;

void func_00452FE0(Obj *self)
{
    v4sf r;

    r = (v4sf)func_00108830();
    r = __builtin_mips5900_vadd(15, r, (v4sf)self->fA0, r);
    self->f30 = (u128)r;
    r = (v4sf)func_00108830();
    r = __builtin_mips5900_vadd(15, r, (v4sf)self->fB0, r);
    self->f40 = (u128)r;
}
