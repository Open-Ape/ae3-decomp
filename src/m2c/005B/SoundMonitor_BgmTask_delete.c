#include "common.h"
#include "m2c_macros.h"
#include "game/sound/SoundMonitor_BgmTask.h"

void CTask_destruct_base(void *);
void allocator_destruct_base_Char(void **);
void allocator_destruct_Char(void *);
void string_Rep_M_dispose(void *, void *);
extern M2C_UNK SoundMonitor_BgmTask_vtable;
void StateStack_destruct(void **);

/* Destroys the debug task for music and gives back its memory. */
void SoundMonitor_BgmTask_delete(SoundMonitor_BgmTask *object) {
    u8 scratch[0x10];
    void **member;
    void **second_member;
    void *self;

    self = object;
    M2C_FIELD(self, M2C_UNK **, 0) = &SoundMonitor_BgmTask_vtable;
    member = self + 0x24;
    second_member = self + 0x1C;
    string_Rep_M_dispose(object->unknown_24 - 0xC, scratch);
    allocator_destruct_Char(scratch);
    allocator_destruct_base_Char(member);
    string_Rep_M_dispose(M2C_FIELD(self, u8 **, 0x1C) - 0xC, scratch);
    allocator_destruct_Char(scratch);
    allocator_destruct_base_Char(second_member);
    StateStack_destruct(self + 0x18);
    CTask_destruct_base(self);
    _ZdlPv(object);
}
