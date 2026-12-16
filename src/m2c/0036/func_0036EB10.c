#include "common.h"

typedef struct Node { struct Node *next; } Node;
extern Node *D_00744DB4;
s32 DIntr(void);
s32 func_0043FBF0(void);

void func_0036EB10(void)
{
    s32 wasEnabled = DIntr();
    Node *head = D_00744DB4;
    Node *it = head->next;

    while (it != head) {
        it = it->next;
        head = D_00744DB4;
    }
    if (wasEnabled) {
        func_0043FBF0();
    }
}
