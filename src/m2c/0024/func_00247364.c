#include "common.h"
extern u8 D_0072D418[];
void func_0036D5A8(void *p);

void func_00247364(void)
{
    func_0036D5A8(D_0072D418);
    /* matching device: keeps the last call before the epilogue (retail makes no tail call here). */
    __asm__("");
}
