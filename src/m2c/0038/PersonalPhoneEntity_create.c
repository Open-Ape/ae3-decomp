#include "common.h"

s32 gameProgress_isSurvival(void);
s32 gameMode_isTimeAttack(void);
void *_Znwj(u32);
void PersonalPhoneEntity_construct(void *, void *);

void *PersonalPhoneEntity_create(void *owner)
{
    void *p;
    if (gameProgress_isSurvival() || gameMode_isTimeAttack())
        return NULL;
    p = _Znwj(0x550);
    PersonalPhoneEntity_construct(p, owner);
    return p;
}
