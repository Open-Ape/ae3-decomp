/* Multiplies the tints and the shades of a text and gives both products and the opacity to all of its letters. */
#include "m2c_ee_packed.h"
#include "text_letter.h"

typedef float Vec __attribute__((vector_size(16)));

/* Iterator over a list of tints. */
struct TintIter {
    TextTint **cur;
    TintIter(TextTint **p) : cur(p) {}
    TextTint *&operator*() const { return *cur; }
    TintIter &operator++() { ++cur; return *this; }
};
inline bool operator==(const TintIter &a, const TintIter &b) { return a.cur == b.cur; }
inline bool operator!=(const TintIter &a, const TintIter &b) { return !(a == b); }

static inline bool empty(TextTint **first, TextTint **last)
{
    return TintIter(first) == TintIter(last);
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
struct Children { NodeList *list; };
static inline Children *childrenOf(TextPanel *panel) { return (Children *)panel->label->children; }

extern "C" {
s128 func_001E2458(TextTint *);
TextLetter *func_003704E8(s32);
s32 func_0037052C(s32);
void func_004CB9B4(TextPanel *self);
}

static inline s128 multiply(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)b);
}

void func_004CB9B4(TextPanel *self)
{
    if (!self->label || !childrenOf(self)->list)
        return;
    s128 shade = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f);
    s128 tint = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f);
    if (!empty(self->tints.first, self->tints.last))
        for (TintIter it = TintIter(self->tints.first); it != TintIter(self->tints.last); ++it)
            tint = multiply(tint, func_001E2458(*it));
    if (!empty(self->shades.first, self->shades.last))
        for (TintIter it = TintIter(self->shades.first); it != TintIter(self->shades.last); ++it)
            shade = multiply(shade, func_001E2458(*it));
    for (NodeIter it = childrenOf(self)->list->begin(); it != childrenOf(self)->list->end(); ++it) {
        s32 handle = *it;
        if ((u8)func_0037052C(handle)) {
            func_003704E8(handle)->opacity = self->opacity;
            func_003704E8(handle)->tint = tint;
            func_003704E8(handle)->shade = shade;
        }
    }
}
