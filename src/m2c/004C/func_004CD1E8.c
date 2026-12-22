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

s32 func_004C9428(Tree *t, Node *n);
#ifdef VERSION_SCPS_15096
s32 func_004CC614(Tree *t, Node *n);
#else
s32 func_004CD2A4(Tree *t, Node *n);
#endif



void func_004CD1E8(Tree *t)
{
    if (t->count != 0) {
#ifdef VERSION_SCPS_15096
        func_004CC614(t, t->header->parent);
#else
        func_004CD2A4(t, t->header->parent);
#endif
        t->count = 0;
        t->header->left = t->header;
        t->header->parent = 0;
        t->header->right = t->header;
    }
}
