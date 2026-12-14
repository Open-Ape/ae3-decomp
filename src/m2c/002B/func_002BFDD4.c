#include "common.h"

typedef struct Node {
    u8 pad[0x80];
    f32 value;
    u8 pad84[8];
    struct Node *next;
} Node;

extern Node *D_006939CC;

void func_002BFDD4(void) {
    Node *n = D_006939CC;
    if (n != 0) {
        while (n->next != 0)
            n = n->next;
        n->value = -1.0f;
    }
}
