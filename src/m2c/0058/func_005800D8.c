#include "common.h"

typedef struct { s128 v[2]; } Name;
typedef struct { s128 r[4]; } Mat;

typedef struct {
    u8 pad0[0x70];
    Name name;
    u128 f90;
    u128 fA0;
    Mat mat;
    s32 fF0;
    s32 fF4;
} Obj;

void func_00321990(Obj *, Name *);

void func_005800D8(Obj *self, Name *name, s32 a2, s32 a3, u128 a4, Mat *m, u128 a6)
{
    self->f90 = a4;
    self->fA0 = a6;
    self->mat = *m;
    self->fF0 = a3;
    self->fF4 = a2;
    self->name = *name;
    func_00321990(self, &self->name);
}
