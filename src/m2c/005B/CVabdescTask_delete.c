#include "common.h"
#include "m2c_macros.h"
#include "game/sound/CVabdescTask.h"

M2C_UNK CTask_destruct_base(void *);
M2C_UNK allocator_destruct_base_Char(void **);
M2C_UNK allocator_destruct_Char(void *);
M2C_UNK string_Rep_M_dispose(void *, void *);
extern M2C_UNK CVabdescTask_vtable;
void _ZdlPv(void *);

/* Destroys the task object and frees its memory. */
void CVabdescTask_delete(CVabdescTask *object) {
    u8 scratch[0x10];
    void **member;
    void **second_member;
    void *self;

    self = object;
    M2C_FIELD(self, M2C_UNK **, 0) = &CVabdescTask_vtable;
    member = self + 0x20;
    second_member = self + 0x1C;
    string_Rep_M_dispose((u8 *)object->unknown_20 - 0xC, scratch);
    allocator_destruct_Char(scratch);
    allocator_destruct_base_Char(member);
    string_Rep_M_dispose(M2C_FIELD(self, u8 **, 0x1C) - 0xC, scratch);
    allocator_destruct_Char(scratch);
    allocator_destruct_base_Char(second_member);
    CTask_destruct_base(self);
    _ZdlPv(object);
}
