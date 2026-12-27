#include "common.h"
typedef union {
    u64 half[2];
    u32 word[4];
} Tag;

extern u32 I3dRender_getWritePointer(void *);
extern s32 I3dRender_setWritePointer(void *, u32);

typedef struct {
    u32 reserved;
    Tag *tail;
    u32 cached[];
} Chain;
typedef struct {
    u32 reserved[4];
    s32 slot;
    u32 address;
} Entry;

s32 I3dRender_endData(void *work, u32 address)
{
    address += 127;
    address &= ~127U;
    return I3dRender_setWritePointer(work, (address << 4 >> 4) | 0x30000000);
}

/* Link a DMA CALL when the cached subchain for this slot changes. */
s32 DrawQueueNode_linkSetupCall(void *work, const Entry *entry)
{
    Chain *chain = (Chain *)((u8 *)work + 0x70d8);
    u32 addr = entry->address;
    if (addr != chain->cached[entry->slot]) {
        Tag *tag;
        chain->cached[entry->slot] = addr;
        tag = (Tag *)I3dRender_getWritePointer(work);
        Tag *tail = chain->tail;
        tail->half[0] = ((u64)((u32)tag << 4 >> 4) << 32) | 0x20000000;
        tail->half[1] = 0;
        tag->half[0] = ((u64)addr << 32) | 0x50000000;
        tag->half[1] = 0;
        addr = (u32)tag + 16;
        tag = (Tag *)addr;
        tag++;
        I3dRender_setWritePointer(work, (u32)tag);
        chain->tail = (Tag *)addr;
    }
    return 0;
}
