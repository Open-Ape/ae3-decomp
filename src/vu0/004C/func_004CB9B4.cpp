/* Multiplies the panel's two color lists and gives both products and the depth to every sprite
 * of the panel's group. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Element { s128 *color; };

/* Iterator over a vector of element pointers. */
struct ElementIter {
    Element **cur;
    ElementIter(Element **p) : cur(p) {}
    Element *&operator*() const { return *cur; }
    ElementIter &operator++() { ++cur; return *this; }
};
inline bool operator==(const ElementIter &a, const ElementIter &b) { return a.cur == b.cur; }
inline bool operator!=(const ElementIter &a, const ElementIter &b) { return !(a == b); }

struct ElementVector { Element **first, **last, **limit; };

static inline bool empty(Element **first, Element **last)
{
    return ElementIter(first) == ElementIter(last);
}

/* Circular list with a head node. */
struct NodeBase { NodeBase *next, *prev; };
struct Node : NodeBase { s32 handle; };
struct NodeIter {
    /* matching device: each iterator takes a 16-byte stack slot. */
    NodeBase *node __attribute__((aligned(16)));
    NodeIter(NodeBase *n) : node(n) {}
    s32 &operator*() const { return ((Node *)node)->handle; }
    NodeIter &operator++() { node = node->next; return *this; }
};
inline bool operator!=(const NodeIter &a, const NodeIter &b) { return a.node != b.node; }

struct NodeList {
    Node *head;
    NodeIter begin() { return NodeIter(head->next); }
    NodeIter end() { return NodeIter(head); }
};
struct Holder { NodeList *list; };
struct Group { u8 pad00[8]; Holder *holder; };

/* Offsets follow the accesses here and in func_004CB1A0. */
struct Panel {
    Group *group;
#ifdef VERSION_SCPS_15096
    u8 pad04[0xD0 - 4];
    f32 depth;
    u8 padD4[0x1C0 - 0xD4];
#else
    u8 pad04[0xDC - 4];
    f32 depth;
    u8 padE0[0x1C0 - 0xE0];
#endif
    ElementVector tints, shades;
};

struct Sprite {
#ifdef VERSION_SCPS_15096
    u8 pad00[0xD0];
    f32 depth;
    u8 padD4[0xF0 - 0xD4];
#else
    u8 pad00[0xB0];
    f32 depth;
    u8 padB4[0xD0 - 0xB4];
#endif
    s128 tint, shade;
};

extern "C" {
s128 func_001E2458(Element *);
Sprite *func_003704E8(s32);
s32 func_0037052C(s32);
void func_004CB9B4(Panel *self);
}

static inline s128 multiply(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)b);
}

void func_004CB9B4(Panel *self)
{
    if (!self->group || !self->group->holder->list)
        return;
    s128 shade = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f);
    s128 tint = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f);
    if (!empty(self->tints.first, self->tints.last))
        for (ElementIter it = ElementIter(self->tints.first); it != ElementIter(self->tints.last); ++it)
            tint = multiply(tint, func_001E2458(*it));
    if (!empty(self->shades.first, self->shades.last))
        for (ElementIter it = ElementIter(self->shades.first); it != ElementIter(self->shades.last); ++it)
            shade = multiply(shade, func_001E2458(*it));
    for (NodeIter it = self->group->holder->list->begin(); it != self->group->holder->list->end(); ++it) {
        s32 handle = *it;
        if ((u8)func_0037052C(handle)) {
            func_003704E8(handle)->depth = self->depth;
            func_003704E8(handle)->tint = tint;
            func_003704E8(handle)->shade = shade;
        }
    }
}
