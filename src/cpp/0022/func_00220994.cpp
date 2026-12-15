/* Build the root-to-node path of node handles by walking the parent links twice. */
#include "common.h"

struct Node {
    s32 x0;
    void *id;
    u8 pad8[0x28];
    s32 parent;
    s32 x34;
};

struct Path {
    void **ids;
    s32 n;
    u8 pad8[8];
    Node *nodes;
};

extern "C" void func_00220994(Path *self, s32 node);

void func_00220994(Path *self, s32 node)
{
    s32 i = node;
    self->n = 0;
    while (i != -1) {
        self->n++;
        if (i == 0) {
            break;
        }
        i = self->nodes[i].parent;
    }
    self->ids = new void *[self->n];
    i = node;
    for (s32 k = self->n - 1; k >= 0; k--) {
        self->ids[k] = self->nodes[i].id;
        i = self->nodes[i].parent;
    }
}
