#include "common.h"
#include "m2c_macros.h"

typedef struct VT { u8 pad[0x10]; void (*f)(void *); } VT;
typedef struct Obj { VT *vt; } Obj;

void func_004EB5C4(void *arg0) {
    Obj *o;

    o = *(Obj **)((u8 *)arg0 + 0x14);
    if (o != NULL) {
        o->vt->f(o);
    }
}
