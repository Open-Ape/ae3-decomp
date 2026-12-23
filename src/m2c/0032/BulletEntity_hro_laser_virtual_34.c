#include "common.h"

typedef struct {
    u128 a, b;
} Name;

s32 func_0036252C(Name *, u128, s32, s32, s32, s32, s32, f32);
void func_003575FC(void *);

extern Name D_0070A5A0;

typedef struct {
    u8 pad[0x30];
    u128 color;
} BulletEntity_hro_laser;

void BulletEntity_hro_laser_virtual_34(BulletEntity_hro_laser *self)
{
    Name name = D_0070A5A0;
    func_0036252C(&name, self->color, 0x40, 0x40, 0, 0, 0, 1.0f);
    func_003575FC(self);
}
