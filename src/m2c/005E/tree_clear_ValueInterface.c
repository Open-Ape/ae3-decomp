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
s32 tree_eraseSubtree_ValueInterface(Tree *t, Node *n);



/* Removes all entries of the map of named values. */
void tree_clear_ValueInterface(Tree *t)
{
    if (t->count != 0) {
        tree_eraseSubtree_ValueInterface(t, t->header->parent);
        t->count = 0;
        t->header->left = t->header;
        t->header->parent = 0;
        t->header->right = t->header;
    }
}
