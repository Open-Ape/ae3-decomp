#include "common.h"
#include "m2c_macros.h"

void exdb_open(s32, s32);
void *operator_new(s32);
s32 exdb_getDefaultAllocator(void);
void NameMap_construct(void *);
s32 exdb_getRowCount(void);
s32 ExdbMainCameraParam_readRows();
s32 ExdbMainCameraParam_addRowNames();
void exdb_close(s32);
extern u8 D_006D80E0[];

/* Copy of the constructor for derived classes, with the default allocator; reads the table of main camera settings
 * from a file in memory; nobody calls it. */
void ExdbMainCameraParam_construct_base(s32 **arg0, s32 arg1, s32 arg2) {
    s32 *o;
    s32 a;
    s32 *p;
    s32 (***al)(void *, s32, void *);

    *arg0 = NULL;
    if (arg1 == 0) {
        return;
    }
    exdb_open(arg1, arg2);
    o = operator_new(0x18);
    a = exdb_getDefaultAllocator();
    NameMap_construct(o + 4);
    o[5] = a;
    M2C_FIELD(o, s32 ***, 0) = arg0;
    *arg0 = o;
    o[2] = exdb_getRowCount();
    p = *arg0;
    al = M2C_FIELD(p, s32 (****)(void *, s32, void *), 0x14);
    p[1] = (**al)(al, p[2] * 0x60, D_006D80E0);
    ExdbMainCameraParam_readRows(*arg0, arg1);
    ExdbMainCameraParam_addRowNames(*arg0);
    exdb_close(arg1);
}
