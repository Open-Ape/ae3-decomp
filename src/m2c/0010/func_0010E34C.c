#include "common.h"

typedef struct Obj_10E34C Obj_10E34C;
struct Obj_10E34C {
    s32 (**vtbl)(Obj_10E34C *);
};

extern s32 func_0015DCF4(void *);
extern Obj_10E34C *func_0015DCDC(void *, s32);
extern void func_0015DC68(void *, s32);

void func_0010E34C(u8 **self, s32 idx, void *dst)
{
    s32 i;

    for (i = 0; i < func_0015DCF4(*self + idx * 4); i++) {
        Obj_10E34C *o = func_0015DCDC(*self + idx * 4, i);
        func_0015DC68(dst, o->vtbl[0](o));
    }
}
