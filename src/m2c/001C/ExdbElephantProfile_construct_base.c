#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbElephantProfile_readRows();
s32 exdb_getDefaultAllocator();
M2C_UNK exdb_open();
M2C_UNK exdb_close();
s32 exdb_getRowCount();
void NameMap_construct(void *);
M2C_UNK **operator_new();
extern M2C_UNK D_006D8960;

/* Copy of the constructor for derived classes, with the default allocator; reads the table of elephant profiles from a
 * file in memory; nobody calls it. */
void ExdbElephantProfile_construct_base(u8 **arg0, s32 arg1, s32 arg2) {
    u8 *p;
    u8 *q;
    s32 h;
    s32 (***obj)(void *, s32, void *);

    *arg0 = NULL;
    if (arg1 != 0) {
        exdb_open(arg1, arg2);
        p = (u8 *)operator_new(0x18);
        h = exdb_getDefaultAllocator();
        NameMap_construct(p + 0x10);
        M2C_FIELD(p, s32 *, 0x14) = h;
        M2C_FIELD(p, u8 ***, 0) = arg0;
        *arg0 = p;
        M2C_FIELD(p, s32 *, 8) = exdb_getRowCount();
        q = *arg0;
        obj = M2C_FIELD(q, s32 (****)(void *, s32, void *), 0x14);
        M2C_FIELD(q, s32 *, 4) = (**obj)(obj, M2C_FIELD(q, s32 *, 8) * 0x90, &D_006D8960);
        ExdbElephantProfile_readRows(*arg0, arg1);
        ExdbElephantProfile_addRowNames(*arg0);
        exdb_close(arg1);
    }
}
