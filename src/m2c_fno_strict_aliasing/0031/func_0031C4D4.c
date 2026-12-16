/* matching device: -fno-strict-aliasing preserves instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

typedef struct Node Node;
struct Node {
    Node *next;
    Node **prev;
    void *object;
};

typedef struct {
    Node *node;
    u8 padding[12];
} Iterator;

void _ZdlPv(void *);
void func_0031BDB0(void *);
void func_0057F53C(Node *, s32);

void func_0031C4D4(Node ***list)
{
    Iterator it[3] __attribute__((aligned(16)));
    Node *end = **list;
    Node *first = end->next;
    Node *next;
    Node **prev;
    Node *node;
    s32 expired;
    void *object;

    it[1].node = end;
    it[0].node = first;
    if (first != end) {
        do {
            func_0031BDB0(it[0].node->object);
            expired = 1;
            object = it[0].node->object;
            if (!(M2C_FIELD(object, f32 *, 0x18) < 0.0f)) {
                expired = 0;
            }
            if ((u8)expired) {
                _ZdlPv(object);
                it[2].node = it[0].node;
                next = it[0].node->next;
                prev = it[0].node->prev;
                node = it[0].node;
                next->prev = prev;
                *prev = next;
                func_0057F53C(node, 1);
                it[1].node = next;
                it[0].node = next;
            } else {
                it[2].node = it[0].node;
                it[0].node = it[0].node->next;
            }
            end = **list;
            it[1].node = end;
        } while (it[0].node != end);
    }
}
