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

extern "C" void *malloc_alloc_allocate(u32 n);
extern "C" void tree_clear_NamedData(Tree *t);
extern "C" void tree_freeHeader_NamedData(Tree *t);

extern "C" Tree D_006999A8;

struct Alloc {
    char pad;
    Alloc() {}
    Alloc(const Alloc &) {}
    void put(Tree *t) { tree_freeHeader_NamedData(t); }
};

/* Makes the map of the layouts by name when the program starts and destroys it when the program ends. */
extern "C" void guide_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        Tree *t = &D_006999A8;
        t->header = 0;
        t->header = (Node *)malloc_alloc_allocate(0x18);
        t->count = 0;
        t->header->color = 0;
        t->header->parent = 0;
        t->header->left = t->header;
        t->header->right = t->header;
    }
    if (((priority ^ 65535) | init) == 0) {
        Tree *t = &D_006999A8;
        tree_clear_NamedData(t);
        Alloc().put(t);
    }
}
