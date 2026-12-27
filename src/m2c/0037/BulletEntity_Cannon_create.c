#include "common.h"

void *operator_new(s32);
void BulletEntity_Cannon_construct(void *, s32);

/* Makes the ball that a cannon fires, from a record with position, velocity and the settings of the cannon. */
void *BulletEntity_Cannon_create(s32 arg0) {
    void *p = operator_new(0x430);
    BulletEntity_Cannon_construct(p, arg0);
    return p;
}
