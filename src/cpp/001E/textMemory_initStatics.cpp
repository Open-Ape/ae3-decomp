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

extern "C" Node *malloc_alloc_allocate(u32 n);
extern "C" void TextMemoryMap_clear(Tree *t);
extern "C" void TextMemoryMap_freeHeader(Tree *t);

extern "C" Tree D_0073A050;

struct Alloc {
    char pad;
    Alloc() {}
    Alloc(const Alloc &) {}
    void put(Tree *t) { TextMemoryMap_freeHeader(t); }
};

/* Makes the empty map of text memory in use at the start of the program, or destroys it at the end. */
extern "C" void textMemory_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        Tree *t = &D_0073A050;
        t->header = 0;
        t->header = malloc_alloc_allocate(0x18);
        t->count = 0;
        t->header->color = 0;
        t->header->parent = 0;
        t->header->left = t->header;
        t->header->right = t->header;
    }
    if (((priority ^ 65535) | init) == 0) {
        Tree *t = &D_0073A050;
        TextMemoryMap_clear(t);
        Alloc().put(t);
    }
}
