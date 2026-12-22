#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

typedef struct VtObj { void (**vt)(struct VtObj *, s32, s32); } VtObj;

void func_0019F4A0(void *arg0, s32 arg1) {
    VtObj *o = M2C_FIELD(arg0, VtObj **, 8);
    if (o != NULL) {
        (*o->vt)(o, arg1, M2C_FIELD(arg0, s32 *, 4));
    }
}
