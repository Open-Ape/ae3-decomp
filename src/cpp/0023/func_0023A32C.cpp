#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    /* matching device: keep the extracted scalar in t7 for the move to the FPU. */
    register f32 f asm("t7");
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Inferred from the 48-byte stride and the links at offset 36. */
struct Node {
    Vec4 pos;
    Vec4 size;
    u8 pad20[4];
    Node *next;
    u8 pad28[8];
};

struct Tree {
    Node *root;
    Node *nodes;
    s32 count;
};

extern "C" {
Node *func_0023A1E4(Tree *t);
void func_0023A728(Node *box, Node *list);
s32 func_0023A224(Node *box);
void func_0023A414(Tree *t, Node *box, s32 depth, s32 axis, f32 mid);
void func_0023A32C(Tree *t);
}

void func_0023A32C(Tree *t)
{
    switch (t->count) {
    case 0:
        t->root = 0;
        break;
    case 1:
        t->root = t->nodes;
        break;
    default:
        for (s32 i = 0; i < t->count - 1; i++)
            t->nodes[i].next = &t->nodes[i + 1];
        t->root = func_0023A1E4(t);
        func_0023A728(t->root, t->nodes);
        t->root->next = t->nodes;
        s32 axis = func_0023A224(t->root);
        func_0023A414(t, t->root, 0, axis, t->root->pos[axis]);
        break;
    }
}
