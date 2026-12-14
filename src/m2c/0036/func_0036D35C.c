#include "common.h"

typedef struct Node {
    s128 key;
    void *value;
    struct Node *next;
} Node;

typedef struct Visitor {
    void (**vtbl)(struct Visitor *, s128, void *);
} Visitor;

typedef struct Table {
    Node **buckets;
} Table;

void func_0036D35C(Table *t, Visitor *v) {
    Node **b = t->buckets;
    s32 i;
    for (i = 127; i >= 0; i--, b++) {
        Node *n;
        for (n = *b; n != 0; n = n->next) {
            v->vtbl[0](v, n->key, n->value);
        }
    }
}
