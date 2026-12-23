#pragma interface
#include "common.h"

extern "C" void func_0010D608(void *) throw();
extern "C" void boss_bossBase_destruct_base(void *) throw();

struct Panel {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Panel() throw();
    unsigned char reserved_4[0xDC];
};

struct boss_FireBall {
    virtual ~boss_FireBall();
    unsigned char reserved_4[0x14C];
    unsigned char panels_150[3][0xE0];
    unsigned char slot_3F0[0x80];
    unsigned char slot_470[0x80];
};

boss_FireBall::~boss_FireBall() {
    boss_FireBall *self = this;
    func_0010D608(self->slot_470);
    func_0010D608(self->slot_3F0);
    if ((Panel *)self->panels_150 != 0) {
        Panel *e = (Panel *)self->panels_150 + 3;
    top:
        if ((Panel *)self->panels_150 != e) {
            e--;
            e->~Panel();
            goto top;
        }
    }
    boss_bossBase_destruct_base(self);
}
