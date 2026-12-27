#include "common.h"
#include "m2c_macros.h"

typedef struct VT {
    u8 pad[0xC];
    void (*f)(void *);
} VT;
typedef struct Obj {
    VT *vt;
} Obj;

/* Passes the interaction step of a frame on to the inner process, if there is one. */
void monkey_AlarmedProcess_interact(void *arg0) {
    Obj *o;

    o = M2C_FIELD(arg0, Obj **, 0x10);
    if (o != NULL) {
        o->vt->f(o);
    }
}
