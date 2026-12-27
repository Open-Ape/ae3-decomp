#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbAnimAttribute_readRows();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *exdb_getDefaultAllocator(void);
M2C_UNK exdb_open();
M2C_UNK exdb_close();
s32 exdb_getRowCount();
void NameMap_construct(void *);
s128 *operator_new();
extern M2C_UNK D_006D6B48;

/* Builds the table of motion speeds from a file in memory, using the memory manager; nobody calls it. */
void ExdbAnimAttribute_construct(void **arg0, s32 arg1, s32 arg2) {
    void **vt;
    void *h;
    u8 *p;
    u8 *q;

    *arg0 = NULL;
    if (arg1 == 0) {
        return;
    }
    exdb_open(arg1, arg2);
    p = (u8 *)operator_new(0x18);
    h = exdb_getDefaultAllocator();
    NameMap_construct(p + 0x10);
    M2C_FIELD(p, void **, 0x14) = h;
    M2C_FIELD(p, void ***, 0) = arg0;
    *arg0 = p;
    M2C_FIELD(p, s32 *, 8) = exdb_getRowCount();
    q = *arg0;
    vt = M2C_FIELD(q, void **, 0x14);
    M2C_FIELD(q, s32 *, 4) = (*(s32 (**)(void *, s32, void *))*vt)(vt, M2C_FIELD(q, s32 *, 8) * 0x30, &D_006D6B48);
    ExdbAnimAttribute_readRows(*arg0, arg1);
    ExdbAnimAttribute_addRowNames(*arg0);
    exdb_close(arg1);
}
