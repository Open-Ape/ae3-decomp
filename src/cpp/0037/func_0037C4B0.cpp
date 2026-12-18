#include "common.h"

/* Header and string layouts inferred from the tree links and 12-byte reference block. */
struct Node {
    s32 color;
    Node *parent;
    Node *left;
    Node *right;
};

struct Tree {
    Node *header;
    s32 count;
};

struct Rep { s32 len, cap, refs; };
/* matching device: align each empty allocator slot on a quadword boundary. */
struct Alloc { u8 pad; Alloc() {} } __attribute__((aligned(16)));
struct String { char *p; };
extern "C" {
extern Tree D_00745158;
extern String D_00745168;
extern Rep D_00772900;
void *func_0044E420(u32);
void func_005E6A80(Tree *);
void func_005E6B30(Tree *);
void func_00626D48(Rep *, Alloc *);
void func_00626C70(Alloc *);
void func_00626C68(String *);

void func_0037C4B0(s32 init, s32 priority)
{
    /* matching device: retain the first allocator slot before the cleanup temporary. */
    Alloc spare;
    s32 mismatch = priority ^ 65535;
    s32 skip = mismatch | (init ^ 1);
    if (!skip) {
        Tree *t = &D_00745158;
        t->header = 0;
        t->header = (Node *)func_0044E420(24);
        t->count = 0;
        t->header->color = 0;
        t->header->parent = 0;
        t->header->left = t->header;
        t->header->right = t->header;
        /* matching device: keep the second initialization test after linking the header. */
        asm("" : "+r"(skip));
    }
    if (!skip) {
        Alloc alloc;
        Rep *base = &D_00772900;
        ++base->refs;
        D_00745168.p = (char *)(base + 1);
        func_00626C70(&alloc);
    }
    if (!(mismatch | init)) {
        Alloc cleanup;
        func_00626D48((Rep *)D_00745168.p - 1, &cleanup);
        func_00626C70(&cleanup);
        func_00626C68(&D_00745168);
        func_005E6A80(&D_00745158);
        func_005E6B30(&D_00745158);
    }
}
}
