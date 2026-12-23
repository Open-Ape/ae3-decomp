#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { u128 a, b; } Name;

typedef struct {
    u8 pad0[0x64];
    s32 count;
    s32 id;
    u8 pad6C[4];
    Vec pos;
    Vec delta;
} ControlTowerEntity;

extern Name D_00719B80;
Vec func_0037A948(ControlTowerEntity *);
s32 entities_find_0020B150(Name *);

void ControlTowerEntity_update(ControlTowerEntity *self)
{
    Vec pos;
    Vec old;

    self->count++;
    pos = func_0037A948(self);
    if (self->count == 1) {
        Name n = D_00719B80;
        self->id = entities_find_0020B150(&n);
        self->pos = pos;
    }
    old = self->pos;
    self->pos = pos;
    self->delta = __builtin_mips5900_vsub(15, pos, old, pos);
}
