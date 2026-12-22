#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();                       /* extern */
extern M2C_UNK D_006BA018;

typedef struct { void *a; s32 b; } Obj_F1D8;
extern s128 D_006AF980;

Obj_F1D8 *func_00522CF8(Obj_F1D8 *arg0) {
    Obj_F1D8 *o = func_0041B800(8);
    o->a = &D_006BA018;
    o->b = arg0->b;
    o->a = &D_006AF980;
    return o;
}
