#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void tree_construct_EventFlagList();
void allocator_destruct_EventFlagListTree();
void vector_construct_EventFlagList();
void allocator_destruct_EventFlagList();
extern M2C_UNK EvInterface_vtable;

/* Makes the event part of an object, through which script orders wait for damage or contact. */
void EvInterface_construct(void *arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *var_s1;
    void *temp_v0;
    void *var_s0;
    void *var_s2;

    var_s2 = arg0;
    M2C_FIELD(var_s2, M2C_UNK **, 0) = &EvInterface_vtable;
    temp_v0 = _Znwj(0x18);
    var_s1 = (void *)(sp + 0x10);
    M2C_FIELD(sp, s8 *, 0x20) = 0;
    var_s0 = temp_v0;
    tree_construct_EventFlagList(temp_v0, (sp + 0x20), sp);
    allocator_destruct_EventFlagListTree(sp);
    vector_construct_EventFlagList(var_s0 + 0xC, var_s1);
    allocator_destruct_EventFlagList(var_s1);
    M2C_FIELD(var_s2, void **, 4) = var_s0;
}
