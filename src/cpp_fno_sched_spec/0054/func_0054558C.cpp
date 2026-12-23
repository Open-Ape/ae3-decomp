/* matching device: -Os -G0 -fno-sched-spec keeps the mode load after the null test. */
#include "common.h"

/* Inferred from the two quadwords passed by address and the mode check at +0xB0. */
struct Name { u128 a, b; };

extern "C" void func_00441F40(void *);

struct Matrix_0054558C {
    u128 m[4];
    /* matching device: construct the matrix in the outgoing stack slot. */
    Matrix_0054558C() { func_00441F40(this); }
};

struct Target_0054558C {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 Test(u128, Matrix_0054558C *);
};

struct Obj_0054558C {
    u8 pad0[0x60];
    Name name;
    u8 pad80[0x30];
    s32 mode;
    s32 padB4;
    Target_0054558C *target;
};

extern "C" u128 D_006F9B70;
extern "C" Target_0054558C *entities_find_0020B130(const Name *);
extern "C" void Entity_kill(void *);

extern "C" s32 func_0054558C(Obj_0054558C *self)
{
    self->target = entities_find_0020B130(&self->name);
    /* matching device: prepare a0 for cleanup on the null edge and after the virtual call. */
    register Obj_0054558C *cleanup asm("a0") = self;
    if (self->target != 0) {
        if (self->mode != 2) {
            return 1;
        }
        Matrix_0054558C m;
        if ((u8)self->target->Test(D_006F9B70, &m)) {
            /* matching device: keep the virtual success return separate from the mode test. */
            __asm__ volatile("" ::: "memory");
            goto ok;
        }
        cleanup = self;
    }
    Entity_kill(cleanup);
    return 0;
ok:
    return 1;
}
