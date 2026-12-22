/* matching device: -Os -G0 --param max-pending-list-length=1 for this instruction order. */
#include "common.h"

/* The two self-links suggest a list sentinel. The last word is unused here. */
typedef struct Node {
    struct Node *next;
    struct Node *prev;
    s32 unused;
} Node;
extern Node *D_0063D838;
Node *func_0044E420(u32);
void func_0049FE28(Node **);
void func_0049FE8C(Node *, s32);

void func_0016DE4C(s32 init, s32 prio) {
    /* matching device: unused local, reserves the retail 16-byte stack area */
    u8 tmp[16];
    /* matching device: test the incoming a0 before saving it for the second branch. */
    register s32 incoming asm("a0") = init;
    u32 test = incoming ^ 1;
    /* matching device: preserve a0 until its exclusive-or result is available. */
    asm("" : "+r"(incoming) : "r"(test));
    init = incoming;
    s32 priority = prio ^ 0xFFFF;

    if ((priority | test) == 0) {
        Node *n = func_0044E420(12);

        /* matching device: keep the back link store separate from the global store. */
        asm("sw %1,%0" : "=m"(n->prev) : "r"(n));
        D_0063D838 = n;
        n->next = n;
    }
    if ((priority | init) == 0) {
        func_0049FE28(&D_0063D838);
        func_0049FE8C(D_0063D838, 1);
    }
}
