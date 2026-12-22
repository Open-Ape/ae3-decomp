#include "common.h"
#include "m2c_macros.h"

s32 func_0036EDAC(); /* extern */
extern M2C_UNK D_007150E8;
extern M2C_UNK D_00715108;

typedef struct {
    s32 size;      /* 0x00 */
    s32 u04;
    s32 size2;     /* 0x08 */
    s32 u0C;
    s32 u10;
    s32 u14;
    s32 u18;
    s32 u1C;
    s32 u20;
    s32 u24;
    s32 u28;
    s32 u2C;
    s32 u30;
    s8 u34; s8 p35[3];
    s32 u38;
    s8 u3C; s8 u3D; s8 p3E[2];
    s32 u40, u44, u48, u4C, u50, u54, u58, u5C, u60;
} Obj;
s32 func_0043DE88();
void func_005B8CF8(Obj *o) {
    o->u1C = 100;
    o->u38 = 200;
    o->size = 0x2D000;
    o->u14 = 0;
    o->size2 = 0x7800;
    o->u18 = 0;
    o->u20 = 0;
    o->u2C = 0;
    o->u30 = 0;
    o->u34 = 0;
    o->u3C = 0;
    o->u3D = 0;
    o->u40 = 0; o->u44 = 0; o->u48 = 0; o->u4C = 0; o->u50 = 0; o->u54 = 0; o->u58 = 0; o->u5C = 0; o->u60 = 0;
    o->u14 = func_0043DE88(0, o->size, 0);
    o->u0C = func_0036EDAC(o->size2, &D_00715108, &D_007150E8);
    o->u10 = func_0043DE88(0, o->size2, 0);
}
