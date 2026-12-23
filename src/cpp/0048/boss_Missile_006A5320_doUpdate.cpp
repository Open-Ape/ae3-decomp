#include "common.h"

struct boss_Missile_006A5320 {
    u8 pad0[0x58];
    s32 state;
    u8 pad5C[0x444];
    u8 timer[4];
};

extern "C" void func_00108F00(void *);
extern "C" void func_00486368(boss_Missile_006A5320 *);
extern "C" void func_00486528(boss_Missile_006A5320 *);
extern "C" void func_00486894(boss_Missile_006A5320 *);

extern "C" void boss_Missile_006A5320_doUpdate(boss_Missile_006A5320 *self)
{
    func_00108F00(self->timer);
    switch (self->state) {
    case 0:
    case 1:
        break;
    case 2:
        func_00486368(self);
        break;
    case 3:
        func_00486528(self);
        break;
    case 4:
        func_00486894(self);
        break;
    }
}
