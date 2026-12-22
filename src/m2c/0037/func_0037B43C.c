#include "common.h"

void *func_0041B800(s32);
void func_005E529C(void *, void *);
void func_005E52DC(void *);

typedef struct {
    s32 a;
    s32 b[3];
    s32 c[3];
} Obj37B43C;

void func_0037B43C(Obj37B43C **arg0) {
    s32 sp0[4];
    Obj37B43C *temp_v0;

    temp_v0 = func_0041B800(0x1C);
    func_005E529C(temp_v0->b, sp0);
    func_005E52DC(temp_v0->c);
    *arg0 = temp_v0;
    temp_v0->a = 1;
}
