#include "common.h"
#include "m2c_macros.h"
#include "game/sound/CVabdescTask.h"

M2C_UNK CTask_destruct_base(void *);
M2C_UNK allocator_destruct_base_Char(void **);
M2C_UNK allocator_destruct_Char(M2C_UNK **);
M2C_UNK string_Rep_M_dispose(void *, M2C_UNK **);
extern M2C_UNK CVabdescTask_vtable;

/* Destroys the task object: releases the two strings with the file names or labels of the set and then the parts
 * common to all tasks. */
void CVabdescTask_destruct(CVabdescTask *self) {
    u8 sp[0x10];
    void **var_s1;
    void **var_s2;
    void *var_s0;

    var_s0 = self;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &CVabdescTask_vtable;
    var_s1 = var_s0 + 0x20;
    var_s2 = var_s0 + 0x1C;
    string_Rep_M_dispose((s32)self->unknown_20 - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(var_s1);
    string_Rep_M_dispose(M2C_FIELD(var_s0, s32 *, 0x1C) - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(var_s2);
    CTask_destruct_base(var_s0);
}
