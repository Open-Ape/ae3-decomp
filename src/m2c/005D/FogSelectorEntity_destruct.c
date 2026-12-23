#include "common.h"

/* Destructor of the class whose vtable is at 0x006B4F60: destroys and frees its vector of words at 0x5C, then
 * becomes its base class (vtable at 0x006A2E90). */
typedef struct {
    void *table;
    u8 pad004[0x58];
    s32 *begin;
    s32 *end;
    s32 *cap;
} FogSelectorEntity;

extern u8 FogSelectorEntity_vtable[];
extern u8 Entity_vtable[];
void func_005DA0B4(s32 *first, s32 *last, s32 arg2);
void func_005DA094(s32 *first, s32 count);

void FogSelectorEntity_destruct(FogSelectorEntity *self)
{
    s32 *b;
    s32 *e;

    self->table = FogSelectorEntity_vtable;
    b = self->begin;
    func_005DA0B4(b, e = self->end, 0);
    func_005DA094(self->begin, self->cap - self->begin);
    self->table = Entity_vtable;
}
