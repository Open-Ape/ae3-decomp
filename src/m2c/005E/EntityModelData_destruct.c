#include "common.h"
#include "m2c_macros.h"

M2C_UNK ValueInterfaceMap_destruct(void *);
void MessagePipe_destruct(void *);
M2C_UNK TrapShadow_destruct(s128 *);
M2C_UNK operator_delete(s128 *);
M2C_UNK allocator_destruct_base_Char(s32);
M2C_UNK allocator_destruct_Char(void *);
M2C_UNK string_Rep_M_dispose(s32, void *);

/* Frees what the inner data of a model holder owns: shadow, label, values and mailbox. */
void EntityModelData_destruct(void *arg0) {
    u8 sp[0x10];
    s128 *var_s0;
    s32 var_s2;
    void *var_s1;

    var_s1 = arg0;
    var_s2 = arg0 + 0x1AC;
    var_s0 = M2C_FIELD(arg0, s128 **, 0x1B4);
    if (var_s0 != NULL) {
        TrapShadow_destruct(var_s0);
        operator_delete(var_s0);
        M2C_FIELD(var_s1, s128 **, 0x1B4) = NULL;
    }
    string_Rep_M_dispose(M2C_FIELD(var_s1, s32 *, 0x1AC) - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(var_s2);
    ValueInterfaceMap_destruct(var_s1 + 0x1A8);
    MessagePipe_destruct(var_s1 + 0x1A0);
}
