#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 *exdb_getDefaultAllocator();
M2C_UNK exdb_open();
M2C_UNK exdb_close();
s32 exdb_getRowCount();
void NameMap_construct(void *);
s128 *operator_new();

typedef struct {
    void *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    void ****f14;
} Obj_func_001BB558;
extern M2C_UNK D_006D7C58;

/* Loads the settings for the dragon of White from a file in memory: reads all rows and indexes them by name; uses the
 * default allocator, nothing calls it. */
void Exdbb_white_DragonParam_construct(Obj_func_001BB558 **arg0, s32 arg1, s32 arg2) {
    void ****q;
    Obj_func_001BB558 *r;
    Obj_func_001BB558 *p;

    *arg0 = 0;
    if (arg1 == 0) {
        return;
    }
    exdb_open(arg1, arg2);
    p = (Obj_func_001BB558 *)operator_new(0x18);
    q = (void ****)exdb_getDefaultAllocator();
    NameMap_construct(&p->f10);
    p->f14 = q;
    p->f0 = arg0;
    *arg0 = p;
    p->f8 = exdb_getRowCount();
    r = *arg0;
    r->f4 = ((s32 (*)(void *, s32, void *))**r->f14)(r->f14, r->f8 * 0xd0, &D_006D7C58);
    Exdbb_white_DragonParam_readRows(*arg0, arg1);
    Exdbb_white_DragonParam_addRowNames(*arg0);
    exdb_close(arg1);
}
