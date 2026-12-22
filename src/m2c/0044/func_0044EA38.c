#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();                       /* extern */
extern M2C_UNK D_006A35A8;
extern M2C_UNK D_006BA018;
extern M2C_UNK D_006BA038;

typedef struct { void *a; void *b; } Obj_EA38;
Obj_EA38 *func_0044EA38(void) {
    Obj_EA38 *o = func_0041B800(8);
    o->a = &D_006BA018;
    o->b = &D_006BA038;
    o->a = &D_006A35A8;
    return o;
}
