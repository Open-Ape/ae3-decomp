#include "common.h"

extern u8 *D_006496F4;
int *func_00290F68(void);
void func_00391084(void *, int);
void func_0026CB60(void)
{
    int *p = func_00290F68();
    func_00391084(D_006496F4 + 44, p[26]);
}
