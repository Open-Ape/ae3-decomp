#include "common.h"

/* matching device: -fno-strict-aliasing keeps the header spill before the first table load. */
/* Layouts inferred from the two counts and the 16-byte array strides. */
typedef struct { u8 pad[24]; const char *name; u32 index; } Item;
typedef struct { Item *item; u8 pad[12]; } Slot;
typedef struct { u32 pad, count; Slot *slots; } Inner;
typedef struct { u8 pad[8]; Inner *table; u32 extra; } Group;
typedef struct { u32 pad, count; Group *groups; } Outer;
typedef struct { u8 pad[8]; Outer *table; } Header;
typedef struct { const char *name; u8 pad[12]; } Name;
int strcmp(const char *, const char *);

/* Writes the number of the texture with the right name into every layer of every material of a model; -1 if there is
 * none. */
s32 I3dModelData_bindTextures(u8 *base, const Name *names, u32 count)
{
    Header *h = (Header *)(base + 16);
    u32 n = h->table->count << 8 >> 8;
    u32 i;
    for (i = 0; i < n; i++) {
        Group *g = &h->table->groups[i];
        u32 m = g->table->count << 8 >> 8;
        u32 j;
        for (j = 0; j < m; j++) {
            /* matching device: add the slot offset to the table base in that order. */
            Slot *slot = (Slot *)((u8 *)g->table->slots + j * sizeof(Slot));
            Item *item = slot->item;
            const char *name = item->name;
            u32 index = -1;
            if (*(const u8 *)name) {
                u32 k;
                for (k = 0; k < count; k++) {
                    const char *s = names[k].name;
                    if (s && !strcmp(name, s)) {
                        index = k;
                        break;
                    }
                }
            }
            item->index = index;
        }
    }
    return 0;
}
