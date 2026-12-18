#include "common.h"

/* The byte links and stride imply a circular list of 16-byte nodes. */
typedef struct {
    u8 prev, next;
    u8 pad[14];
} Node;
extern Node *D_0062EB94;
/* matching device: retain the two separate reads of the list head. */
extern volatile s32 D_0062EB90;
extern s32 D_0072D840;

s32 func_00100DE0(s32 i)
{
    Node *table = D_0062EB94;
    Node *e = &table[i];
    s32 next = e->next;
    s32 prev = e->prev;
    Node *after = &table[next];
    Node *before = &table[prev];

    if (next == i) {
        next = -1;
        D_0062EB90 = next;
    } else {
        /* matching device: separate link updates from the head calculation. */
        asm volatile("" ::: "t7");
        before->next = next;
        after->prev = prev;
        s32 test = D_0062EB90;
        s32 head = D_0062EB90;
        /* matching device: replace the second read only when the first equals i. */
        asm("movz %0,%1,%2" : "+r"(head) : "r"(prev), "r"(test ^ i));
        D_0062EB90 = head;
    }
    e->prev = 255;
    e->next = 255;
    return D_0072D840 == i ? -1 : next;
}
