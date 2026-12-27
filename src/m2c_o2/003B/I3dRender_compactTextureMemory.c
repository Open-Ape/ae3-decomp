#include "common.h"

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    u8 pad8[0x18];
    u32 flags;
    u8 pad24[0x8];
    s32 size;
} Node;

typedef struct Heap {
    u8 pad0[0x6868];
    Node list;
} Heap;

s32 VramBlock_free(Node *n);
s32 VramBlock_moveBefore(Node *n, s32 a, Node *m);
s32 I3dRender_returnVramBlock(Heap *h, Node *m);

/* Collects scattered blocks into one of the wanted size (in pages) by moving textures in between; returns it or 0.
 * Also run at the end of each frame. */
Node *I3dRender_compactTextureMemory(Heap *h, u32 mask, s32 size)
{
    Node *head = &h->list;
    Node *n;
    Node *m;

    for (n = h->list.next; n != head; n = n->next) {
        if (n->flags & mask) {
            VramBlock_free(n);
            if (n->size >= size) {
                return n;
            }
            for (m = n->next; m != head; m = n->next) {
                if (!(m->flags & mask)) {
                    VramBlock_moveBefore(n, 0, m);
                } else {
                    n->size += m->size;
                    I3dRender_returnVramBlock(h, m);
                    if (n->size >= size) {
                        return n;
                    }
                }
            }
            return 0;
        }
    }
    return 0;
}
