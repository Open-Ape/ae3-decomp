#include "common.h"

typedef struct Node {
    s32 color;
    struct Node *parent;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct Tree {
    Node *header;
    s32 count;
} Tree;

s32 TextMemoryMap_eraseSubtree(Tree *t, Node *n);

/* Removes all entries from the map of text memory in use. */
void TextMemoryMap_clear(Tree *t)
{
    if (t->count != 0) {
        TextMemoryMap_eraseSubtree(t, t->header->parent);
        t->count = 0;
        t->header->left = t->header;
        t->header->parent = 0;
        t->header->right = t->header;
    }
}
