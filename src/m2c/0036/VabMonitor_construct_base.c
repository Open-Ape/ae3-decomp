#include "common.h"
#include "m2c_macros.h"

M2C_UNK CTask_construct_base();
s32 SHandle_none();
extern M2C_UNK VabMonitor_vtable;

typedef struct {
    void *vt;
    s32 pad[4];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Obj_func_0036ADD0;

/* Makes the debug page for sound effects with bank 3 and effect 7; copy for derived classes, not used. */
void VabMonitor_construct_base(Obj_func_0036ADD0 *arg0) {
    CTask_construct_base(arg0, SHandle_none());
    arg0->f24 = 0;
    arg0->f20 = 0;
    arg0->f14 = 0;
    arg0->f18 = 3;
    arg0->f1C = 7;
    arg0->vt = &VabMonitor_vtable;
}
