#include "common.h"
#include "m2c_macros.h"

s128 *func_0041B800();                  /* extern */
extern M2C_UNK D_006AE488;

typedef struct {
    void *vt;
    u8 b4;
    u8 b5;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
} S228230;

void func_00228230(s32 arg0) {
    S228230 *p;

    p = (S228230 *)func_0041B800(0x18);
    p->vt = &D_006AE488;
    p->b4 = 0;
    p->b5 = 0;
    p->x8 = arg0;
    p->xC = 0;
    p->x10 = 0;
    p->x14 = 0;
}
