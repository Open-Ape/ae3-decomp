#include "common.h"

typedef union Tag {
    u64 dw[2];
    union Tag *p[4];
} Tag;

typedef struct Item {
    u8 pad0[0x10];
    s32 slot;
    u32 value;
    u32 addr;
    Tag *next;
} Item;

typedef struct Chain {
    s32 unk0;
    Tag *tag;
    u32 slots[1];
} Chain;

Tag *I3dRender_getWritePointer(u8 *work);
s32 I3dRender_setWritePointer(u8 *work, Tag *tag);

/* Link a DMA REF for the item, first through a new CALL packet when the cached value of its slot changes. */
s32 DrawQueueNode_linkPacketWithSetup(u8 *work, Item *item) {
    Chain *c = (Chain *)(work + 0x70D8);
    Tag *tag = c->tag;
    u32 value = item->value;

    /* matching device: the branch hint orders the saved registers (value in s0, tag in s1). */
    if (__builtin_expect(value != c->slots[item->slot], 1)) {
        Tag *link;
        Tag *ref;
        u32 a;
        u64 v;
        c->slots[item->slot] = value;
        link = I3dRender_getWritePointer(work);
        tag->dw[1] = 0;
        tag->dw[0] = ((u64)((u32)link << 4 >> 4) << 32) | 0x20000000;
        link->dw[0] = ((u64)value << 32) | 0x50000000;
        link->dw[1] = 0;
        ref = link + 1;
        link = item->next; /* matching device: ending the link's life here keeps ref in a register of its own. */
        a = item->addr;
        a = a << 4 >> 4;
        ref->dw[1] = 0;
        v = (u64)a << 32;
        ref->dw[0] = v | 0x20000000;
        tag = item->next;
        I3dRender_setWritePointer(work, ref + 1);
    } else {
        u32 a;
        u64 v;
        a = item->addr;
        a = a << 4 >> 4;
        tag->dw[1] = 0;
        v = (u64)a << 32;
        tag->dw[0] = v | 0x20000000;
        tag = item->next;
    }
    c->tag = tag;
    return 0;
}

/* Forget the cached value of the item's slot. */
s32 DrawQueueNode_forgetSetup(u8 *work, Item *item) {
    Chain *c = (Chain *)(work + 0x70D8);
    c->slots[item->slot] = 0;
    return 0;
}
