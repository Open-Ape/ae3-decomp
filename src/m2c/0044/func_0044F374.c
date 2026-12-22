#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();                       /* extern */
extern s128 D_006A3818;
extern M2C_UNK D_006BA018;
extern M2C_UNK D_006BA1B8;

typedef struct { void *a; void *b; } Obj_F374;
Obj_F374 *func_0044F374(void) {
    Obj_F374 *o = func_0041B800(8);
    o->a = &D_006BA018;
    o->b = &D_006BA1B8;
    o->a = &D_006A3818;
    return o;
}
