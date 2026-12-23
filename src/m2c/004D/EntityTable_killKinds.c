#include "common.h"
#include "m2c_macros.h"

void Entity_kill(void *);

typedef struct ObjB4DD278 {
    u8 pad0[0x48];
    s32 kind;
    u32 state;
} ObjB4DD278;

void EntityTable_killKinds(void *arg0, s32 mask) {
    ObjB4DD278 **p = (ObjB4DD278 **)((u8 *)arg0 + 8);
    ObjB4DD278 **end = (ObjB4DD278 **)((u8 *)arg0 + 0x408);

    for (; p != end; p++) {
        ObjB4DD278 *o = *p;
        s32 ok = 0;
        if (o != NULL) {
            ok = o->state < 2U;
        }
        if (ok & 0xFF) {
            s32 bit = 1 << o->kind;
            if (mask & bit) {
                Entity_kill(o);
            }
        }
    }
}
