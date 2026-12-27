#include "common.h"

typedef struct { u8 pad[0x88]; int digit; } Digit;
typedef struct {
    u8 pad[0x7DC];
    int first, second;
    u8 pad7E4[0x78];
    Digit *a, *b;
    u8 pad864[8];
    Digit *c, *d;
} Display;

/* Sets the four digit pictures of the search panel to the chosen month and day. */
void Fortune12Signs_showSearchDate(Display *p)
{
    /* matching device: keep the division operands and results in their retail registers */
    register int first asm("t3") = p->first;
    register Digit *left asm("t4") = p->a;
    asm("" : "+r"(first) : "r"(left));
    register int q0 asm("t6") = first / 10;
    asm("" : "+r"(q0));
    int r0 = first % 10;
    left->digit = q0;
    p->b->digit = r0;
    register int second asm("t3") = p->second;
    asm("" : "+r"(second));
    register int q1 asm("t7") = second / 10;
    asm("" : "+r"(q1));
    int r1 = second % 10;
    p->c->digit = q1;
    p->d->digit = r1;
}
