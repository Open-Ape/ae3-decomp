#include "common.h"
#include "m2c_macros.h"
#include "game/entity/Liq.h"

M2C_UNK MemoryManager_free(s32);
extern M2C_UNK Entity_vtable;
extern M2C_UNK Liq_vtable;

void Liq_destruct(Liq *self) {
    self->vtable = &Liq_vtable;
    MemoryManager_free((s32)self->first);
    MemoryManager_free((s32)self->second);
    self->vtable = &Entity_vtable;
}
