#include "common.h"

typedef struct Factory Factory;
struct Factory {
    void *(**vtbl)(Factory *, void *);
};

typedef struct {
    void *start;
    void **names;
    s32 count;
    u8 pad0C[0xC];
    u8 (*slots)[8];
} Table;

s32 EntityHandle_isValid(void *);
void EntityHandle_assign(void *, void *);
void AimList_clear(Table *);

/* Attempts a launch while the next shot slot is free, records successful shots and clears every mark even if some
 * launches were skipped. */
void HomingList_launchShots(Table *self, Factory *factory)
{
    s32 i;
    s32 used = 0;

    for (i = 0; i < self->count; i++) {
        void *slot = self->slots[used];

        if (!EntityHandle_isValid(slot)) {
            void *obj = factory->vtbl[0](factory, self->names[i]);

            if (obj) {
                EntityHandle_assign(slot, obj);
                used++;
            }
        }
    }
    AimList_clear(self);
}
