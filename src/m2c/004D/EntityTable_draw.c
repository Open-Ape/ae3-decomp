#include "common.h"
#include "m2c_macros.h"

typedef struct ObjB4DD508 {
    void (**vt)(struct ObjB4DD508 *);
} ObjB4DD508;

void EntityTable_draw(void *arg0) {
    ObjB4DD508 **p = (ObjB4DD508 **)((u8 *)arg0 + 8);
    ObjB4DD508 **end = (ObjB4DD508 **)((u8 *)arg0 + 0x408);

    for (; p != end; p++) {
        ObjB4DD508 *o = *p;
        s32 ok = 0;
        if (o != NULL) {
            ok = M2C_FIELD(o, u32 *, 0x4C) < 2U;
        }
        if (ok & 0xFF) {
            o->vt[8](o);
        }
    }
}
