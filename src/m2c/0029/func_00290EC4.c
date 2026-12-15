#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Obj290;

typedef struct {
    s32 w[16];
} Elem290;

extern s8 D_0072D4B8;
extern Obj290 D_00772748;
extern Elem290 *D_00691FD8;
s32 func_00523008(s32 *p);
s32 func_0052301C(s32 *p);
Elem290 *func_0036D6F4(s32 *p, s32 a);
s32 func_00428B80(void (*fn)(void));
void func_00291148(void);

s32 func_00290EC4(s32 a)
{
    Elem290 *e;

    if (!D_0072D4B8) {
        Obj290 *o = &D_00772748;
        o->f0 = 0;
        o->f8 = 0;
        func_00523008(&o->f10);
        func_0052301C(&o->f14);
        *(volatile s8 *)&D_0072D4B8 = 1;
        func_00428B80(func_00291148);
    }
    {
        Obj290 *q = &D_00772748;
        e = func_0036D6F4(&q->f10, a);
    }
    if (e != 0)
        return e - D_00691FD8;
    return -1;
}
