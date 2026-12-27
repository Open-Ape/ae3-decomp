#include "common.h"

typedef union Tag {
    u64 dw[2];
    union Tag *p[4];
} Tag;

typedef struct Item {
    u8 pad0[0x10];
    s32 slot;
    u32 addr;
    Tag *next;
} Item;

typedef struct Chain {
    s32 unk0;
    Tag *tag;
    s32 slots[1];
} Chain;

s32 DrawQueueNode_linkPacket(u8 *work, Item *item) {
    Chain *c = (Chain *)(work + 0x70D8);
    Tag *tag = c->tag;
    u32 a; u64 v;
    c->slots[item->slot] = 0;
    a = item->addr;
    a = a << 4 >> 4;
    tag->dw[1] = 0;
    v = (u64)a << 32;
    tag->dw[0] = v | 0x20000000;
    tag = item->next;
    c->tag = tag;
    return 0;
}
