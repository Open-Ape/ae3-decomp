/* Debug view of a box tree: the pad walks the selected node, then every box is drawn; the selected one is red,
   its next and child nodes are blue and the rest are green. Names are inferred. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Pad {
    s32 held, pressed, words[4];
};

struct Node {
    u128 center, size;
    s32 pad20;
    Node *parent, *next, *child;
};

struct Boxes {
    Node *root;
    Node *nodes;
    u32 count;
};

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the scalar pairs before joining them into one quadword. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

extern "C" {
extern Pad D_006496F8;
extern bool D_006490C4;
extern Node *D_0073B984;
void func_0023A978(Node *, u128);

/* The pad state is copied through a reference, as a getter would return it. */
static inline const Pad &Current() { return D_006496F8; }

void func_0023A798(Boxes *self)
{
    Pad pad = Current();
    if (pad.pressed & 0x40)
        D_006490C4 = !D_006490C4;
    Node *old = D_0073B984;
    if (!old) {
        D_0073B984 = self->root;
    } else {
        if (D_006490C4) {
            if (pad.pressed & 4)
                D_0073B984 = self->root;
            if (pad.pressed & 0x20)
                D_0073B984 = D_0073B984->next;
            if (pad.pressed & 0x10)
                D_0073B984 = D_0073B984->child;
            if (pad.pressed & 8)
                D_0073B984 = D_0073B984->parent;
        }
        if (!D_0073B984)
            D_0073B984 = old;
        s32 step = pad.pressed & 1;
        if (step) {
            /* An empty loop in the original too. */
            for (u32 i = 0; i < self->count; i++)
                ;
        }
    }
    for (u32 i = 0; i < self->count; i++) {
        u128 color;
        if (D_0073B984 == &self->nodes[i])
            color = Pack(1.0f, 0.0f, 0.0f, 1.0f);
        else if (D_0073B984->next == &self->nodes[i] || D_0073B984->child == &self->nodes[i])
            color = Pack(0.0f, 0.0f, 1.0f, 1.0f);
        else
            color = Pack(0.0f, 1.0f, 0.0f, 1.0f);
        func_0023A978(&self->nodes[i], color);
    }
}
}
