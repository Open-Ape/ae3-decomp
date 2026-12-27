#include "common.h"

typedef struct Node {
    u8 pad0[0x8];
    struct Node *next;
    u8 padC[0x14];
    u32 flags;
} Node;

s32 I3dRender_clearCandidates(u8 *obj);
s32 VramBlock_moveBefore(Node *node, s32 mode, Node *head);
s32 I3dRender_mergeCheapestRun(u8 *obj, Node *node, s32 arg);
s32 I3dRender_compactTextureMemory(u8 *obj, s32 mode, s32 arg);

s32 I3dRender_findTextureSpace(u8 *obj, s32 arg)
{
    Node *head = (Node *)(obj + 0x6868);
    Node *n;
    s32 r;

    I3dRender_clearCandidates(obj);
    for (n = *(Node **)(obj + 0x6870); n != head; n = n->next) {
        if (n->flags & 0x11) {
            n->flags |= 0x1000;
            VramBlock_moveBefore(n, 3, head);
            r = I3dRender_mergeCheapestRun(obj, n, arg);
            if (r != 0) {
                return r;
            }
        }
    }
    r = I3dRender_compactTextureMemory(obj, 1, arg);
    if (r != 0) {
        return r;
    }
    r = I3dRender_compactTextureMemory(obj, 0x11, arg);
    if (r != 0) {
        return r;
    }
    return 0;
}
