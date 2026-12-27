#include "common.h"

/* The empty allocator and the two key fields are inferred from the stack and member offsets. */
struct Alloc {
    Alloc() {}
    Alloc(const Alloc &) {}
};

struct Key {
    u128 word;
    Key() { word = 0; }
    Key(const Key &k) { word = k.word; }
};

struct Node {
    void *begin;
    void *end;
    void *cap;
    bool flag;
    s32 value;
    u8 pad14[0xC];
    Key firstKey;
    Key secondKey;
};

extern "C" void vector_construct_RevivePoint(Node *, const Alloc &);

/* Makes the part that decides where the player returns, with an empty list of points and the owning object. */
extern "C" void IfcReviveEx_construct(Node **out, s32 word)
{
    Node *p = (Node *)operator new(sizeof(Node));
    Alloc a;
    /* matching device: the allocator copy accounts for the second stack slot. */
    Alloc copy = a;
    vector_construct_RevivePoint(p, a);
    p->value = word;
    /* matching device: with -fno-strict-aliasing, form the zero quadword before
       publishing the node and clearing its flag. */
    u128 value;
    asm("por %0,$0,$0" : "=r"(value));
    asm("" : "+r"(value));
    *out = p;
    p->flag = false;

    Key z;
    z.word = value;
    p->firstKey = z;
    p->secondKey = z;
}
