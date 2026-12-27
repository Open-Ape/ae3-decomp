#include "common.h"

u128 powerLoader_findGroundWithin(u128 *, s32, f32);
void Puppet_setPosition(void *, u128 *);

typedef struct {
    u8 pad[0xC];
    s32 fC;
    u8 pad10[0x30];
    u128 q40;
} Object;

/* When the loader is not jumping, adjusts its height to a surface within 10 units above or below, if found. */
void powerLoader_putOnGround(Object *self)
{
    u128 v = self->q40;
    u128 r = powerLoader_findGroundWithin(&v, self->fC, 10.0f);
    Puppet_setPosition(self, &r);
}
