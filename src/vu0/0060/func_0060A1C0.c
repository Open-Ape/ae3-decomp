#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

typedef struct {
    v4sf q0;
    v4sf q10;
    u8 f20;
    u8 pad21[3];
    s32 f24;
    s32 f28;
    s32 f2C;
    u8 f30[0x70];
    u8 fA0[0x70];
    v4sf q110;
    s32 f120;
    s32 f124;
} Obj;

void func_0037A6DC(void *, f32);
void func_00379864(void *);

void func_0060A1C0(Obj *p, s32 a1, s32 a2)
{
    func_0037A6DC(&p->f24, 0.0f);
    func_0037A6DC(&p->f28, 0.0f);
    p->f2C = a1;
    func_00379864(p->f30);
    func_00379864(p->fA0);
    p->f124 = a2;
    p->f120 = 0;
    p->q110 = vz;
    p->q10 = vz;
    p->q0 = vz;
    p->f20 = 0;
}
