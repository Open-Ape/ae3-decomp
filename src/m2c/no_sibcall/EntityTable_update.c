#include "common.h"
#include "game/objects/EntityTable.h"

typedef struct Item Item;
struct Item {
    void (**vt)(Item *);
    u8 pad[0x44];
    s32 kind;
    u32 state;
    u8 active;
};

extern char D_006E0318[];
void profiler_beginSection(void *, u32);
void profiler_endSection(void *);

/* matching device: the no_sibcall folder retains the final call and epilogue. */
void EntityTable_update(EntityTable *self)
{
    profiler_beginSection(D_006E0318, 0x8000FF00);
    Item **p = (Item **)(self->entries);
    Item **end = (Item **)(&self->unknown_408);
    for (; p != end; ++p) {
        Item *o = *p;
        u32 mask = self->unknown_408;
        s32 ok = 0;
        if (o != NULL) {
            s32 enabled = o->state < 2U;
            /* matching device: keep the byte conversion after the state comparison. */
            __asm__("" : "+r"(enabled));
            if (!(enabled & 255))
                goto test;
            if (o->active || (mask & (1U << o->kind)))
                ok = 1;
        }
test:
        if (ok & 255)
            o->vt[10](o);
    }
    profiler_endSection(D_006E0318);
}
