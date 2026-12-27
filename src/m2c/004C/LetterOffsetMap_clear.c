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
#ifdef VERSION_SCPS_15096
s32 LetterWidths_eraseSubtree(Tree *t, Node *n);
#else
s32 LetterOffsetMap_eraseSubtree(Tree *t, Node *n);
#endif



/* Removes all entries from the map of letter corrections. */
void LetterOffsetMap_clear(Tree *t)
{
    if (t->count != 0) {
#ifdef VERSION_SCPS_15096
        LetterWidths_eraseSubtree(t, t->header->parent);
#else
        LetterOffsetMap_eraseSubtree(t, t->header->parent);
#endif
        t->count = 0;
        t->header->left = t->header;
        t->header->parent = 0;
        t->header->right = t->header;
    }
}
