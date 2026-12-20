#include "common.h"

/* The embedded link at +0x8C is detached before insertion on either end. */
typedef struct Link Link;
struct Link { Link *prev, *next; };
typedef struct { u8 pad[0x8C]; Link link; } Item;

void func_00520210(u8 *base, s32 idx, Item *obj, s32 head)
{
    /* matching device: keep the two biased bases in t5 and t6. */
    register u8 *left asm("t5") = base + 12;
    /* matching device: keep the scaled index live with the left base. */
    Link *next = obj->link.next;
    register u32 off asm("t7") = (u32)idx << 4;
    asm("" : "+r"(off) : "r"(left));
    register u8 *right asm("t6") = base + 16;

    /* matching device: use distinct registers for the biased address sums. */
    register u8 *a asm("t4");
    register u8 *b asm("t3");
    asm("addu %0,%1,%2" : "=r"(a) : "r"(off), "r"(left));
    asm("addu %0,%1,%2" : "=r"(b) : "r"(off), "r"(right));
    /* matching device: compute the unbiased row in t7 before applying field offsets. */
    register u8 *row asm("t7");
    asm("addu %0,%1,%2" : "=r"(row) : "r"(base), "r"(off));

    /* matching device: constrain the head mask and the two sentinel addresses. */
    asm("" : "+r"(head) : "r"(row));
    head &= 255;
    asm("" : "+r"(row), "+r"(obj) : "r"(head));
    register Link *start asm("t2") = (Link *)(row + 28);
    Link *stop = (Link *)(row + 44);
    /* matching device: keep the stop address in a0 while the link uses t5. */
    asm("" : "+r"(start) : "r"(head) : "t0", "a1");
    Link **tail = (Link **)(a + 32);
    Link **front = (Link **)(b + 16);
    Link *link = &obj->link;

    if (next) {
        Link *prev = link->prev;
        prev->next = next;
        link->next->prev = prev;
    }
    if (head) {
        Link *first = *front;
        obj->link.prev = start;
        obj->link.next = first;
        Link *old = *front;
        *front = link;
        old->prev = link;
    } else {
        Link *last = *tail;
        obj->link.next = stop;
        obj->link.prev = last;
        Link *old = *tail;
        *tail = link;
        old->next = link;
    }
}
