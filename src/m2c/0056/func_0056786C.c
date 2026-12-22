#include "common.h"
#include "m2c_macros.h"

typedef struct VT {
    u8 pad[0xC];
    void (*f)(void *);
} VT;
typedef struct Obj {
    VT *vt;
} Obj;

void func_0056786C(void *arg0) {
    Obj *o;

    o = M2C_FIELD(arg0, Obj **, 0x14);
    if (o != NULL) {
        o->vt->f(o);
    }
}
