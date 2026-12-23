/* matching device: -Os -G0 -fno-schedule-insns -fno-delayed-branch preserves instruction ordering and register allocation. */
#include "common.h"

struct Rec_00512C4C {
    u8 pad0[0x40];
    bool b40;
};

extern "C" void ***func_00281870() throw();
extern "C" s32 func_00281994(void *) throw();
extern "C" void **func_0027CDB0(s32, const void *) throw();
extern "C" void func_00513B98(void *, void *, s32) throw();
extern "C" void func_00513AE0(void *) throw();
extern "C" void func_00512228(void *) throw();
extern "C" void func_00512278(void *) throw();
extern "C" void func_005121D0(void *) throw();

struct M30_00512C4C {
    u8 raw[0x30];
    ~M30_00512C4C() { func_005121D0(this); }
};

struct B_00512C4C {
    u8 pad0[0x30];
    M30_00512C4C m30;
    u8 m60[4];
    u8 m64[4];
    u8 m68[4];
    void *begin;
    void *end;
    ~B_00512C4C();
};

B_00512C4C::~B_00512C4C()
{

    void *v = m68;
    B_00512C4C *self = this;
    Rec_00512C4C *r = (Rec_00512C4C *)func_0027CDB0(func_00281994(func_00281870()), self);
    /* matching device: retain the zero third argument. */
    s32 count = 0;
    /* matching device: retain the register dependency. */
    __asm__("" : "+r"(count));
    if (r != 0) {
        r->b40 = true;
    }
    func_00513B98(self->begin, self->end, count);
    func_00513AE0(v);
    func_00512228(self->m64);
    func_00512278(self->m60);
}
