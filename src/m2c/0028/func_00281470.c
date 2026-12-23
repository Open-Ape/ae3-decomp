#include "common.h"
#include "m2c_macros.h"

typedef struct VT { u8 pad[16]; void (*f)(void *, void *); } VT;
typedef struct VObj { VT *vt; } VObj;

void func_00281470(void *arg0, void *arg1) {
    VObj *o;

    o = M2C_FIELD(arg0, VObj **, 0x48);
    if (o != NULL) {
        o->vt->f(o, arg1);
    }
}
