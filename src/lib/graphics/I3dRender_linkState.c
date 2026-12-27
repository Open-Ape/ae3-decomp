#include "common.h"

typedef union Tag {
    u64 dw[2];
    union Tag *p[4];
} Tag;

typedef struct Chain {
    s32 unk0;
    Tag *tag;
} Chain;

typedef struct Node {
    u8 pad0[0xC];
    void *xC;
} Node;

u32 I3dRender_getWritePointer(u8 *work);
s32 I3dRender_setWritePointer(u8 *work, u32 addr);
u32 I3dRender_writeTextureUpload(u8 *work, u32 addr);
s32 DrawQueue_linkIntoChain(u8 *work, void *node);

s32 I3dRender_linkState(u8 *work, Node *node)
{
    u32 a = I3dRender_getWritePointer(work);
    Chain *c = (Chain *)(work + 0x70D8);
    Tag *tag = c->tag;

    tag->dw[1] = 0;
    tag->dw[0] = ((u64)(a << 4 >> 4) << 32) | 0x20000000;
    a = I3dRender_writeTextureUpload(work, a);
    c->tag = (Tag *)a;
    a += 0x10;
    I3dRender_setWritePointer(work, a);
    DrawQueue_linkIntoChain(work, node->xC);
    return 0;
}
