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
s32 tree_eraseSubtree_SoundResourceSlot(Tree *t, Node *n);



/* Removes all names from a map of sound sets; the sets themselves are not deleted. */
void tree_clear_SoundResourceSlot(Tree *t)
{
    if (t->count != 0) {
        tree_eraseSubtree_SoundResourceSlot(t, t->header->parent);
        t->count = 0;
        t->header->left = t->header;
        t->header->parent = 0;
        t->header->right = t->header;
    }
}
