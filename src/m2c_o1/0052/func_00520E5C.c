/* matching device: -O1 keeps the link updates in loop order. */
#include "common.h"

typedef struct Link {
    struct Link *prev;
    struct Link *next;
    s32 a;
    s32 b;
} Link;

typedef struct {
    u8 pad[0x1C];
    Link links[9];
} LinkPool;

void func_00520E5C(LinkPool *self)
{
    /* matching device: keep the loop counter live in t2. */
    register s32 i asm("t2");
    for (i = 0; i < 9;) {
        /* matching device: keep the scaled offset in t6 before updating the index. */
        register s32 off asm("t6") = i * 16;
        __asm__("" : "+r"(off));
        /* matching device: retain the row address in t7 across the increment. */
        register LinkPool *row asm("t7") = (LinkPool *)((u8 *)self + off);

        ++i;
        __asm__("" : "+r"(i), "+r"(row));

        /* matching device: preserve a separate store base in t3. */
        register LinkPool *dest asm("t3") = row;
        __asm__("" : "+r"(dest));
        /* matching device: form the next link in t4 before reusing t7. */
        register Link *next asm("t4") = row->links + 1;
        __asm__("" : "+r"(next));
        /* matching device: reuse the original row register for the previous link. */
        register Link *prev asm("t7") = (Link *)((u8 *)row + 12);

        dest->links[0].next = next;
        dest->links[0].prev = prev;
        dest->links[0].b = 0;
    }
    self->links[8].next = 0;
    self->links[0].prev = 0;
}
