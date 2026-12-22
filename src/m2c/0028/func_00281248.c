#include "common.h"
#include "m2c_macros.h"

typedef struct VT { u8 pad[4]; void (*f)(void *); } VT;
typedef struct VObj { VT *vt; } VObj;

void func_00281248(void *arg0) {
    VObj *o;

    o = M2C_FIELD(arg0, VObj **, 0x48);
    if (o != NULL) {
        o->vt->f(o);
    }
    M2C_FIELD(arg0, VObj **, 0x48) = NULL;
}
