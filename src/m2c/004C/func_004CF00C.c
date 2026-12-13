#include "common.h"
#include "m2c_macros.h"

void func_001F064C(void *);
void _ZdlPv(void *);

typedef struct Node { struct Node *next; } Node;

s32 func_004CF00C(Node **arg0, Node **arg1, s32 arg2) {
    Node *next;
    Node *current;
    void *value;

    current = *arg0;
    if (current != *arg1) {
        do {
            value = M2C_FIELD(current, void **, 8);
            if (value != NULL) {
                func_001F064C(value);
                _ZdlPv(value);
            }
            next = (*arg0)->next;
            *arg0 = next;
            current = next;
        } while (next != *arg1);
    }
    return arg2;
}
