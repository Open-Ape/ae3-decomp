#include "common.h"

extern int D_00696FC8;
void func_001010C0(void);

void func_0031A4A0(void)
{
    if (!D_00696FC8)
        func_001010C0();
    ++D_00696FC8;
}
