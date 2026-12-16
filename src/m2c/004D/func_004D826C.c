#include "common.h"
#include "m2c_macros.h"

typedef struct { u128 a, b; } Name;
void func_004D6118(Name *);
extern s8 D_0072D3C8;
extern Name D_00772030;

void func_004D826C(void *self)
{
    /* matching device: reserve the space used for the temporary name. */
    u8 space[0x20];
    /* matching device: keep the zero quadword in t5 for both stores. */
    register u128 zero asm("t5");
    void **current;
    void **old;
    void **next;

again:
    current = M2C_FIELD(self, void ***, 4);
    next = M2C_FIELD(*current, void **(**)(void **), 8)(current);
    if (next) {
        old = M2C_FIELD(self, void ***, 4);
        if (old) {
            M2C_FIELD(*old, void (**)(void **), 4)(old);
        }
        M2C_FIELD(self, void ***, 4) = next;
        goto again;
    }
    if (!D_0072D3C8) {
        func_004D6118(&D_00772030);
        D_0072D3C8 = 1;
    }
    /* matching device: retain the second store address in t6. */
    register s8 *ptr asm("t6") = (s8 *)&D_00772030;
    zero = 0;
    /* matching device: keep the packed zero live through the end of the function. */
    __asm__("" : "+r"(zero));
    D_00772030.a = zero;
    *(u128 *)((u8 *)ptr + 0x10) = zero;
}
