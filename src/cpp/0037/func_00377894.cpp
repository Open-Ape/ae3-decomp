#include "common.h"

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

extern "C" void *func_0044E420(u32 n);
extern "C" void func_00541F74(Tree *t);
extern "C" void func_005422F4(Tree *t);

extern "C" Tree D_006999A8;

struct Alloc {
    char pad;
    Alloc() {}
    Alloc(const Alloc &) {}
    void put(Tree *t) { func_005422F4(t); }
};

extern "C" void func_00377894(s32 init, s32 priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        Tree *t = &D_006999A8;
        t->header = 0;
        t->header = (Node *)func_0044E420(0x18);
        t->count = 0;
        t->header->color = 0;
        t->header->parent = 0;
        t->header->left = t->header;
        t->header->right = t->header;
    }
    if (((priority ^ 65535) | init) == 0) {
        Tree *t = &D_006999A8;
        func_00541F74(t);
        Alloc().put(t);
    }
}
