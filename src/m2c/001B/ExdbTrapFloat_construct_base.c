#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbTrapFloat_readRows();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *exdb_getDefaultAllocator(void);
M2C_UNK exdb_open();
M2C_UNK exdb_close();
s32 exdb_getRowCount();
void NameMap_construct(void *);
s128 *operator_new();
extern M2C_UNK D_006D65D0;

/* Copy of the constructor for derived classes, with the default allocator; reads the table of floating platforms from
 * a file in memory; nobody calls it. */
void ExdbTrapFloat_construct_base(void **arg0, s32 arg1, s32 arg2) {
    u8 *p;
    u8 *q;
    void *a;
    s32 (***al)(void *, s32, void *);

    *arg0 = NULL;
    if (arg1 != 0) {
        exdb_open(arg1, arg2);
        p = (u8 *)operator_new(0x18);
        a = exdb_getDefaultAllocator();
        NameMap_construct(p + 0x10);
        M2C_FIELD(p, void **, 0x14) = a;
        M2C_FIELD(p, void ***, 0) = arg0;
        *arg0 = p;
        M2C_FIELD(p, s32 *, 8) = exdb_getRowCount();
        q = *arg0;
        al = M2C_FIELD(q, s32 (****)(void *, s32, void *), 0x14);
        M2C_FIELD(q, s32 *, 4) = (**al)(al, M2C_FIELD(q, s32 *, 8) * 0x50, &D_006D65D0);
        ExdbTrapFloat_readRows(*arg0, arg1);
        ExdbTrapFloat_addRowNames(*arg0);
        exdb_close(arg1);
    }
}
