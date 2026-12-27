#include "common.h"

typedef struct VT {
    u8 pad[0xC];
    void (*f)(void *);
} VT;

typedef struct Obj {
    VT *vt;
} Obj;

/* Passes the interaction step of a frame on to the inner process, if there is one. */
void monkey_PickUpGadgetProcess_interact(void *arg0) {
    Obj *o = *(Obj **)((u8 *)arg0 + 0x10);

    if (o != NULL) {
        o->vt->f(o);
    }
}
