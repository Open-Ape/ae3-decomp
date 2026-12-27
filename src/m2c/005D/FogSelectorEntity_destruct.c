#include "common.h"
#include "game/entity/FogSelectorEntity.h"

extern u8 FogSelectorEntity_vtable[];
extern u8 Entity_vtable[];
void FogSelectorEntries_deleteAll(s32 *first, s32 *last, s32 arg2);
void vector_free_FogSelectorEntry(s32 *first, s32 count);

void FogSelectorEntity_destruct(FogSelectorEntity *self)
{
    s32 *b;
    s32 *e;

    self->vtable = FogSelectorEntity_vtable;
    b = self->entries;
    FogSelectorEntries_deleteAll(b, e = self->entriesEnd, 0);
    vector_free_FogSelectorEntry(self->entries, (s32 *)self->entriesLimit - (s32 *)self->entries);
    self->vtable = Entity_vtable;
}
