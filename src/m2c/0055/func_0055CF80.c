#include "common.h"
#include "m2c_macros.h"

typedef struct VT { void *f0; void *f4; void *f8; void (*fC)(void *); } VT;
typedef struct Obj { VT *vt; } Obj;
void func_0055CF80(void *arg0) {
    Obj *o = M2C_FIELD(arg0, Obj **, 8);
    if (o != NULL) {
        o->vt->fC(o);
    }
}
