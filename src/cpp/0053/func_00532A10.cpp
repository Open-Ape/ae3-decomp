#include "common.h"

struct Obj_00532A10 {
    u8 pad0[5];
    bool active;
    u8 pad6[0x12];
    s32 state;
    u8 pad1C[0x54];
    u8 m70[0xD0];
    u8 m140[0x1A0];
    u8 m2E0[4];
};

extern "C" void func_005328B8(Obj_00532A10 *);
extern "C" void func_005351F8(Obj_00532A10 *);
extern "C" void func_00534D70(void *);
extern "C" void func_00533E44(void *);
extern "C" void func_005331A0(void *);

extern "C" void func_00532A10(Obj_00532A10 *self)
{
    if (self->active) {
        func_005351F8(self);
        switch (self->state) {
        case 0:
            func_00534D70(self->m2E0);
            func_00533E44(self->m140);
            func_005331A0(self->m70);
            break;
        case 1:
            func_00534D70(self->m2E0);
            func_00533E44(self->m140);
            func_005331A0(self->m70);
            break;
        case 2:
            func_00534D70(self->m2E0);
            func_00533E44(self->m140);
            func_005331A0(self->m70);
            break;
        case 3:
        case 4:
            break;
        }
    } else {
        func_005328B8(self);
    }
}
