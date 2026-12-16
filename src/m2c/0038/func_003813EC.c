#include "common.h"

s32 func_00236928(void);
s32 func_00236878(void);
void *_Znwj(u32);
void func_005EF340(void *, void *);

void *func_003813EC(void *owner)
{
    void *p;
    if (func_00236928() || func_00236878())
        return NULL;
    p = _Znwj(0x550);
    func_005EF340(p, owner);
    return p;
}
