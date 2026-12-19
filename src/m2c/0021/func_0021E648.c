#include "common.h"

typedef struct Header {
    u16 f0;
    u16 count;
} Header;

typedef struct Node {
    u8 pad[0x30];
    Header *header;
} Node;

Node *func_0021D898(void *owner, u128 name);
Node *func_0021DA2C(void *owner, u128 name);
void func_0021DB64(Node *node, u128 name, s32 flag);
Node *func_0021B404(Node *node, s32 index);

void func_0021E648(void *owner, u128 name, u128 first, u128 rest)
{
    Node *node;
    Node *cur;
    Header *header;
    u128 value;
    s32 i;

    node = func_0021D898(owner, name);
    if (node == NULL) {
        node = func_0021DA2C(owner, name);
        if (node == NULL)
            return;
    }
    header = node->header;
    cur = node;
    value = first;
    for (i = 0; i < header->count + 1; i++) {
        func_0021DB64(cur, value, 0);
        value = rest;
        cur = func_0021B404(node, i);
    }
}
