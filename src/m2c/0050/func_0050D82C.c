#include "common.h"

typedef struct {
    u8 pad[0x20];
    s32 id;
    u8 pad24[0xC];
} Entry;

typedef struct {
    Entry *items;
    s32 count;
} List;

typedef struct {
    s32 pad0;
    s32 id;
    void *found;
} Obj;

void func_0050D82C(Obj *self, void *value, List *list)
{
    s32 i;
    Entry *e;

    if (self->found == 0) {
        e = list->items;
        for (i = 0; i < list->count; i++, e++) {
            if (e->id == self->id) {
                self->found = value;
                return;
            }
        }
    }
}
