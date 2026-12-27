#include "common.h"
#include "m2c_macros.h"

struct Obj;
struct VT { u8 pad[0x10]; s32 (*fn)(struct Obj *, s32, s32); };
struct Obj { struct VT *vt; };
struct Holder { u8 pad[0x10]; struct Obj *obj; };

/* The player strikes during the behaviour of a shoveling monkey: asks the process that it has started whether the
 * monkey dodges. */
s32 monkey_ShovelProcess_startParry(struct Holder *arg0, s32 arg1, s32 arg2) {
    struct Obj *o = arg0->obj;
    if (o != NULL) {
        return o->vt->fn(o, arg1, arg2);
    }
    return arg2;
}
