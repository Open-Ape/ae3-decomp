#include "common.h"
typedef struct { s128 lo, hi; } Name;

void *_Znwj(u32);
void Puppet_construct(void *, void *, s128, s128, const Name *, const Name *);
void Puppet_setCulling(void *, s32);
void Puppet_show(void *, s32);
Name Octaword_fromText(const char *);
extern Name D_006D5F20, D_006D5F40;

/* Makes the block of ice in which the mammoth version of the elephant is frozen at first, and the hidden model of the
 * broken ice. */
void ElephantIce_initialize(void **self, const s128 *a, const s128 *b)
{
    Name first, second;
    if (!self[0]) {
        /* matching device: keep the allocated object in s0 across name construction. */
        register void *p asm("s0") = _Znwj(0x180);
        /* matching device: bind the allocation to the pinned register. */
        __asm__("" : "+r"(p));
        first = D_006D5F20;
        second = Octaword_fromText(0);
        Puppet_construct(p, 0, *a, *b, &first, &second);
        self[0] = p;
        Puppet_setCulling(p, 0);
        ((u8 *)self[0])[0xAC] = 0;

        p = _Znwj(0x180);
        second = D_006D5F40;
        first = Octaword_fromText(0);
        Puppet_construct(p, 0, *a, *b, &second, &first);
        self[1] = p;
        Puppet_setCulling(p, 0);
        u8 *secondObject = (u8 *)self[1];
        secondObject[0xAC] = 0;
        Puppet_show(secondObject, 0);
        ((u8 *)self)[8] = 0;
    }
}
