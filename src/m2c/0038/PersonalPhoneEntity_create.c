#include "common.h"

s32 func_00236928(void);
s32 func_00236878(void);
void *_Znwj(u32);
void PersonalPhoneEntity_construct(void *, void *);

void *PersonalPhoneEntity_create(void *owner)
{
    void *p;
    if (func_00236928() || func_00236878())
        return NULL;
    p = _Znwj(0x550);
    PersonalPhoneEntity_construct(p, owner);
    return p;
}
