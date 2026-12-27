#include "common.h"
#include "m2c_macros.h"

typedef struct VT {
    u8 pad[0xC];
    void (*f)(void *);
} VT;

typedef struct Obj {
    VT *vt;
} Obj;

/* Called once per frame before the update; passes the call on to the process that the route action !freeze has started. */
void monkey_RouteFreezeProcess_interact(void *arg0) {
    Obj *o;

    o = M2C_FIELD(arg0, Obj **, 8);
    if (o != NULL) {
        o->vt->f(o);
    }
}
