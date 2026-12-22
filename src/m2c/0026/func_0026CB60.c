#include "common.h"

extern u8 *D_006496F4;
int *func_00290F68(s32);
void func_00391084(void *, int);
void func_0026CB60(s32 arg0)
{
    int *p = func_00290F68(arg0);
    func_00391084(D_006496F4 + 44, p[26]);
}
