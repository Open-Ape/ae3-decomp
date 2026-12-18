#include "common.h"

extern "C" u128 func_0044BD80(u128, s32, f32);
struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 v) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word into a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 v) const
{
    p->q = func_0044BD80(p->q, i, v);
}

/* The field names are inferred from the state checks and position update. */
struct State {
    u8 pad[0x60];
    s32 state;
    u8 gap[8];
    f32 timer;
    u8 gap70[8];
    u8 limit;
    u8 gap79[0x77];
    Vec4 pos;
    u8 gap100[0x20];
    f32 step, rate;
};

extern "C" {
void func_00104470(void *, s32);
void func_001043E8(void *, s32, u8);

void func_0048FBE4(State *self)
{
    s32 state = -1;
    if (!self->limit && !(self->timer > 0.0f))
        state = self->state;
    switch (state) {
    case -1:
        break;
    case 0:
        func_00104470(self, 1);
        break;
    case 1: {
        f32 x = self->pos[0];
        if (-260.0f < x) {
            /* matching device: keep both lane references for the update. */
            self->pos[0] = self->pos[0] - self->rate * self->step;
        } else {
            func_001043E8(self, 1, 1);
        }
        break;
    }
    }
}
}
