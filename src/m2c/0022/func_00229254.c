#include "common.h"

typedef struct {
    u8 data[0x10];
} E_00229254;

typedef struct {
    E_00229254 *begin;
    E_00229254 *end;
} Vec_00229254;

void func_00228FF8(void *, s8 *);
void func_004ECFA4(E_00229254 *e);

void func_00229254(Vec_00229254 **p, s8 *arg1)
{
    u32 i = 0;
    Vec_00229254 *v;

    func_00228FF8(*p, arg1);
    v = *p;
    goto test;
body:
    func_004ECFA4((E_00229254 *)((u8 *)v->begin + (i++ << 4)));
test:
    if (i < (u32)(v->end - v->begin)) {
        goto body;
    }
}
