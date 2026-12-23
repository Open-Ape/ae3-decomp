#include "common.h"
#include "m2c_macros.h"

typedef struct VT { u8 pad[12]; void (*f)(void *, s128, s128); } VT;
typedef struct VObj { VT *vt; } VObj;

void func_00281440(void *arg0, s128 key, s128 value) {
    VObj *o;

    o = M2C_FIELD(arg0, VObj **, 0x48);
    if (o != NULL) {
        o->vt->f(o, key, value);
    }
}
