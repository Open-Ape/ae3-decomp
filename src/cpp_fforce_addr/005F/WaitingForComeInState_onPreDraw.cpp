#include "common.h"

struct Matrix { u128 row[4]; };

/* Four entries with a stride of 0x2E0 and three vectors in each. */
struct Entry {
    u8 active;
    u8 pad1[0xB0 - 1];
    u128 pos, rot, size;
    u8 padE0[0x2E0 - 0xE0];
};

struct Owner {
    u8 pad0[0x130];
    Entry entries[4];
    u8 padCB0[0x10DC - 0xCB0];
    u8 enabled;
    u8 pad10DD[0x10E8 - 0x10DD];
    u8 state[1];
};

struct WaitingForComeInState {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x40 - 0x18];
    s32 count;
};

extern "C" {
void func_0028572C(s32, u128, Matrix *, u128, Owner *, s32);
Matrix *func_00359E74(Matrix *, u128);
u8 func_00381A78(void *);
void func_00441F40(Matrix *);
bool func_005F875C(Owner *);
}

/* matching device: -fforce-addr keeps the row offset across the two tests. */
extern "C" void WaitingForComeInState_onPreDraw(WaitingForComeInState *self)
{
    ++self->count;
    if (self->owner->enabled) {
        for (s32 i = 0; i < 4; ++i) {
            Owner *base = self->owner;
            /* matching device: form the byte offset before the first access. */
            u32 offset = i * sizeof(Entry);
            Entry *current = (Entry *)((u8 *)base->entries + offset);
            if (current->active && func_00381A78(base->state) &&
                func_005F875C(self->owner)) {
                Owner *owner = self->owner;
                Entry *entry = &owner->entries[i];
                Matrix copy;
                Matrix m;
                u128 rot = entry->rot;
                func_00441F40(&m);
                copy = *func_00359E74(&m, rot);
                func_0028572C(1, entry->pos, &copy, entry->size, owner, i + 100);
            }
        }
    }
}
