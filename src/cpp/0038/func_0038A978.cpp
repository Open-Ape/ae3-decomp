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
extern "C" void func_005B80C4(Tree *t);
extern "C" void func_005B80AC(Tree *t);

extern "C" Tree D_00699D28;

struct Alloc {
    char pad;
    Alloc() {}
    Alloc(const Alloc &) {}
    void put(Tree *t) { func_005B80AC(t); }
};

extern "C" void func_0038A978(s32 init, s32 priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        Tree *t = &D_00699D28;
        t->header = 0;
        t->header = (Node *)func_0044E420(0x18);
        t->count = 0;
        t->header->color = 0;
        t->header->parent = 0;
        t->header->left = t->header;
        t->header->right = t->header;
    }
    if (((priority ^ 65535) | init) == 0) {
        Tree *t = &D_00699D28;
        func_005B80C4(t);
        Alloc().put(t);
    }
}
