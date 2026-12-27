#include "common.h"

struct Name { u128 a, b; };
struct Node { Name name; u128 value; void *ref; };
extern "C" {
void Matrix_construct(void *);
void EntityHandle_constructOrEmpty(void *, void *);
extern const u128 D_00707900;
}

struct SnapWatch {
    Node *node;
    u128 matrix[4];
    SnapWatch(const Name &);
};

SnapWatch::SnapWatch(const Name &key)
{
    Matrix_construct(matrix);
    Node *n = new Node;
    n->name = key;
    n->value = D_00707900;
    EntityHandle_constructOrEmpty(&n->ref, 0);
    node = n;
}
