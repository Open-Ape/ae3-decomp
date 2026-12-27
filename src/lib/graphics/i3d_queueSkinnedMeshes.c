#include "common.h"

typedef struct { u32 address; } DmaAddress;
typedef struct { u32 pad[2]; s8 *map; s16 index; } Item;
typedef struct { Item *item; u8 pad[12]; } Group;
typedef union Resource {
    struct {
        s32 id;
        u32 count;
        union Resource *children;
        s32 fieldC;
    };
    u32 words[4];
} Resource;
typedef struct {
    u8 pad[0x814];
    char *buffer;
} Context;
typedef struct {
    u8 pad[0x90];
    u32 address;
    u8 pad94[8];
    Resource *root;
    u8 padA0[8];
    s32 fieldA8, fieldAC;
} State;
typedef struct {
    u8 pad[0x10];
    u32 *queue;
    s32 sorted, field18;
    DmaAddress *targets;
    s32 index;
} Packet;

Packet *I3dMaterialPackets_get(Context *, Resource *, s32);
void i3d_queueDeformedMeshes(Group *, u32 *, s32, u32, DmaAddress *, s8 *, u32, u8 *, s32, s32, u8, Context *, State *);
void i3d_queueSkinnedGroup(Group *, u32 *, s32, u32, DmaAddress *, s8 *, u32, u8, char *, State *);
void i3d_queueSkinnedGroupSorted(Group *, u32 *, s32, u32, DmaAddress *, s8 *, u32, u8, Context *, State *);

static inline s32 useBatch(s32 flags, State *state)
{
    s32 enabled = 0;
    if (flags & 3) {
        if (!state->fieldAC) {
            /* matching device: the empty barrier preserves the branch-likely that sets the flag. */
            asm("");
        } else {
            enabled = 1;
        }
    }
    return enabled;
}

void i3d_queueSkinnedMeshes(Context *ctx, Group *begin, Group *end, s32 mode, s32 flags, State *state)
{
    s32 enabled = useBatch(flags, state);
    u8 active = enabled;
    Group *p = begin;

    do {
        Item *item = p->item;
        Resource *resource = &state->root->children->children[item->index];
        Packet *info = I3dMaterialPackets_get(ctx, resource, state->fieldA8);
        s8 *map = item->map;
        u32 count = (resource->children->count << 8) >> 8;
        u32 *queue = info->queue;
        u32 address = state->address;
        s32 index = info->index;
        DmaAddress *targets = info->targets;
        if (!active) {
            if (!info->sorted)
                i3d_queueSkinnedGroup(p, queue, index, address, targets, map, count, mode == 2, ctx->buffer, state);
            else
                i3d_queueSkinnedGroupSorted(p, queue, index, address, targets, map, count, mode == 2, ctx, state);
        } else {
            i3d_queueDeformedMeshes(p, queue, index, address, targets, map, count, 0, mode, flags, info->sorted != 0, ctx, state);
        }
        if (++p == end)
            return;
    } while (1);
}
