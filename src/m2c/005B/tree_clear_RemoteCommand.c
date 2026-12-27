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
s32 tree_eraseSubtree_RemoteCommand(Tree *t, Node *n);



/* Removes all names from the command map; the commands themselves are not deleted. */
void tree_clear_RemoteCommand(Tree *t)
{
    if (t->count != 0) {
        tree_eraseSubtree_RemoteCommand(t, t->header->parent);
        t->count = 0;
        t->header->left = t->header;
        t->header->parent = 0;
        t->header->right = t->header;
    }
}
