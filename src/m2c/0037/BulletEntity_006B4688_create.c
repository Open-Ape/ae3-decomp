#include "common.h"

void *func_0041B800(s32);
void BulletEntity_006B4688_construct(void *, s32);

void *BulletEntity_006B4688_create(s32 arg0) {
    void *p = func_0041B800(0x430);
    BulletEntity_006B4688_construct(p, arg0);
    return p;
}
