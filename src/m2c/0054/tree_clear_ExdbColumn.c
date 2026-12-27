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
s32 tree_eraseSubtree_ExdbColumn(Tree *t, Node *n);



/* Removes all entries of the map from column name to column record in the reader for exdb files. */
void tree_clear_ExdbColumn(Tree *t)
{
    if (t->count != 0) {
        tree_eraseSubtree_ExdbColumn(t, t->header->parent);
        t->count = 0;
        t->header->left = t->header;
        t->header->parent = 0;
        t->header->right = t->header;
    }
}
