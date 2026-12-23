#include "common.h"

struct Name { u128 a, b; };
struct Node { Name name; u128 value; void *ref; };
extern "C" {
void func_00441F40(void *);
void EntityHandle_constructOrEmpty(void *, void *);
extern const u128 D_00707900;
}

struct B_00314E70 {
    Node *node;
    u128 matrix[4];
    B_00314E70(const Name &);
};

B_00314E70::B_00314E70(const Name &key)
{
    func_00441F40(matrix);
    Node *n = new Node;
    n->name = key;
    n->value = D_00707900;
    EntityHandle_constructOrEmpty(&n->ref, 0);
    node = n;
}
