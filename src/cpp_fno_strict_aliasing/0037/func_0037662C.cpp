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

extern "C" void func_005D9994(Node *, const Alloc &);

extern "C" void func_0037662C(Node **out, s32 word)
{
    Node *p = (Node *)operator new(sizeof(Node));
    Alloc a;
    /* matching device: the allocator copy accounts for the second stack slot. */
    Alloc copy = a;
    func_005D9994(p, a);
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
