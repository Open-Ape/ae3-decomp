/* matching device: -mvu0-use-vf1-vf31 keeps the matrix product in the VU. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec column[4]; } Matrix;

/* Slot 3 fills the first matrix using the supplied key. */
typedef struct Actor Actor;
struct Actor { int (**vt)(Actor *, s128, Matrix *); };

Matrix *func_00359F44(Matrix *, Matrix *);
s32 func_0037A8AC(s32);
void func_00441F40(void *);
extern s128 D_0071AD50;

void func_005F7288(void *self, void *arg)
{
    Matrix local[3];

    if (func_0037A8AC((s32)arg)) {
        func_00441F40(&local[0]);
        Actor *actor = M2C_FIELD(self, Actor **, 4);
        actor->vt[3](actor, D_0071AD50, &local[0]);
        func_00441F40(&local[2]);
        Matrix *m = func_00359F44(&local[2], &local[0]);

        /* matching device: keep the point in vf2 and copy each column through vf1. */
        register Vec point asm("vf2") = M2C_FIELD(arg, Vec *, 0x30);
        register Vec column asm("vf1") = m->column[0];
        Vec acc = __builtin_mips5900_vmulbc(15, column, point, 1, column);
        M2C_FIELD(self, _Bool *, 0x120) = 1;
        local[1].column[0] = column;

        column = m->column[1];
        acc = __builtin_mips5900_vmaddbc(15, acc, column, point, 2, acc);
        local[1].column[1] = column;

        column = m->column[2];
        acc = __builtin_mips5900_vmaddbc(15, acc, column, point, 4, acc);
        local[1].column[2] = column;

        column = m->column[3];
        point = __builtin_mips5900_vmaddbc(15, acc, column, point, 8, point);
        local[1].column[3] = column;
        M2C_FIELD(self, Vec *, 0x100) = point;
    }
}
