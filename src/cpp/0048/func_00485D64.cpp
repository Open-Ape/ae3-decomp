#include "common.h"

struct Obj_00485D64 {
    u8 pad0[0x58];
    s32 state;
    u8 pad5C[0x444];
    u8 timer[4];
};

extern "C" void func_00108F00(void *);
extern "C" void func_00486368(Obj_00485D64 *);
extern "C" void func_00486528(Obj_00485D64 *);
extern "C" void func_00486894(Obj_00485D64 *);

extern "C" void func_00485D64(Obj_00485D64 *self)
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
