#include "common.h"

extern "C" void func_0020AF68(void *);

struct Obj_004DD1EC {
    virtual ~Obj_004DD1EC();
    u8 pad4[0x48];
    u32 state;
    bool IsIdle() { return state < 2; }
};

struct Owner_004DD1EC {
    u8 pad0[8];
    Obj_004DD1EC *objs[256];
};

extern "C" void func_004DD1EC(Owner_004DD1EC *self)
{
    Obj_004DD1EC **p = self->objs;
    Obj_004DD1EC **end = self->objs + 256;

    for (; p != end; p++) {
        if (*p != 0) {
            if ((*p)->IsIdle()) {
                func_0020AF68(*p);
            }
            delete *p;
            *p = 0;
        }
    }
}
