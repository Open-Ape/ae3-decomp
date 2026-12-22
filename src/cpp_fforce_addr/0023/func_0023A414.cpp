/* Splits a bounding-box tree node: hands the boxes in its list to a lower and an upper child and recurses into them.
 * Names are inferred.
 * matching device: -fforce-addr keeps the addresses of the two output lists in registers. */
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

/* Inferred from the 48-byte stride and the links at offsets 36, 40 and 44. */
struct Node {
    Vec4 pos;
    Vec4 size;
    u8 pad20[4];
    Node *next;
    Node *below, *above;
};

struct Tree {
    Node *root;
    Node *nodes;
    s32 count;
};

extern "C" {
Node *func_0023A1E4(Tree *t);
void func_0023A628(Tree *t, Node *box, Node **first, Node **second);
void func_0023A680(Tree *t, Node *box, Node **below, Node **above, s32 axis, f32 limit);
void func_0023A728(Node *box, Node *list);
s32 func_0023A224(Node *box);
}

extern "C" void func_0023A414(Tree *t, Node *box, s32 depth, s32 axis, f32 mid)
{
    s32 belowAxis = -1, aboveAxis = -1;
    Node *first = box->next;
    Node *second = first->next;
    if (second->next == 0) {
        box->below = first;
        first->next = 0;
        box->above = second;
        box->next = 0;
        /* matching device: one more use of the depth gives it the lower saved register. */
        asm("" : : "r"(depth));
        return;
    }
    Node *below, *above;
    func_0023A680(t, box, &below, &above, axis, mid);
    if (!below || !above) {
        box->next = below ? below : above;
        func_0023A628(t, box, &below, &above);
    }
    if (below == 0) {
        box->below = 0;
    } else if (below->next == 0) {
        box->below = below;
    } else {
        box->below = func_0023A1E4(t);
        func_0023A728(box->below, below);
        box->below->next = below;
        belowAxis = func_0023A224(box->below);
    }
    if (above == 0) {
        box->above = 0;
    } else if (above->next == 0) {
        box->above = above;
    } else {
        box->above = func_0023A1E4(t);
        func_0023A728(box->above, above);
        box->above->next = above;
        aboveAxis = func_0023A224(box->above);
    }
    if (depth < 16) {
        if (belowAxis >= 0)
            func_0023A414(t, box->below, depth + 1, belowAxis, box->below->pos[belowAxis]);
        if (aboveAxis >= 0)
            func_0023A414(t, box->above, depth + 1, aboveAxis, box->above->pos[aboveAxis]);
    }
}
