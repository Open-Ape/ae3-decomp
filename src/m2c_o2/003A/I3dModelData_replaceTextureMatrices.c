#include "common.h"

/* Types inferred from three nested 16-byte tables and the byte identifier. */
typedef struct { u8 pad[65]; u8 id; } Item;
typedef struct { u8 pad[12]; u8 changed; } Parent;
typedef struct { Item *item; u8 pad[12]; } Slot;
typedef struct { u8 pad[52]; u32 count; Slot *slots; } Payload;
typedef struct { u8 pad[8]; Payload *data; u32 unknown; } Child;
typedef struct { u32 pad, count; Child *children; } Group;
typedef struct { Parent *parent; u32 unknown; Group *group; u32 pad; } Entry;
typedef struct { u32 pad, count; Entry *entries; } List;
typedef struct { u8 pad[8]; List *list; } Root;

/* Exchanges the matrices of one kind, probably texture projections, in all layers of all materials and marks those
 * materials as changed. No caller in the game. */
/* matching device: -O2 preserves the scheduling of the three nested loops. */
s32 I3dModelData_replaceTextureMatrices(u8 *base, Item *item)
{
    /* matching device: keep the address of the embedded table root in a0. */
    register Root *root asm("a0") = (Root *)(base + 16);
    asm("" : "+r"(root));
    /* matching device: reload the list after reading its low 24-bit count. */
    s32 n = (((volatile Root *)root)->list->count << 8) >> 8;
    s32 i, j, k;
    u8 id = item->id;
    for (i = 0; i < n; ++i) {
        Entry *e = &root->list->entries[i];
        s32 m = (e->group->count << 8) >> 8;
        for (j = 0; j < m; ++j) {
            Child *child = &e->group->children[j];
            s32 count = (child->data->count << 8) >> 8;
            for (k = 0; k < count; ++k) {
                Slot *slot = &child->data->slots[k];
                if (slot->item->id == id) {
                    slot->item = item;
                    e->parent->changed = 1;
                }
            }
        }
    }
    return 0;
}
