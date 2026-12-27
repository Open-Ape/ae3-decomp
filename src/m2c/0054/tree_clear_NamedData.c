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
s32 tree_eraseSubtree_NamedData(Tree *t, Node *n);



/* Removes all entries of the map from names to addresses (rows of exdb files, layouts of the guide). */
void tree_clear_NamedData(Tree *t)
{
    if (t->count != 0) {
        tree_eraseSubtree_NamedData(t, t->header->parent);
        t->count = 0;
        t->header->left = t->header;
        t->header->parent = 0;
        t->header->right = t->header;
    }
}
