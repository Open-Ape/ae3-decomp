#include "common.h"

typedef struct { s128 pos; _Bool set; } Result;
extern Result D_00693E50;
int func_00221644(void);
void func_002EB0E8(s32);

s32 func_005D1D20(void)
{
    if (func_00221644()) {
        func_002EB0E8(2);
        D_00693E50.pos = ((s128 *)func_00221644())[3];
        D_00693E50.set = 1;
        return 1;
    }
    return 0;
}
