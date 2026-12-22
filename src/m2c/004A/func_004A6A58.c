#include "common.h"
#include "m2c_macros.h"

typedef struct VT { void *f0; void (*f4)(void *); } VT;
typedef struct Obj { VT *vt; } Obj;
s32 func_004A6A58(void *arg0) {
    Obj *o = M2C_FIELD(arg0, Obj **, 8);
    o->vt->f4(o);
    return 0;
}
