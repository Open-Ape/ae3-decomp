#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK D_006AD618;

typedef struct { void *vt; s32 x; } S004CCA6C;
S004CCA6C *func_004CCA6C(S004CCA6C *arg0) {
    S004CCA6C *obj;

    obj = (S004CCA6C *)func_0041B800(8);
    obj->x = arg0->x;
    obj->vt = &D_006AD618;
    return obj;
}
