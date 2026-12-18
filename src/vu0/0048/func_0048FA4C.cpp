#include "common.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 permits the architectural constant in vf0. */
register v4sf unit asm("vf0");
struct Matrix { s128 x, y, z, w; };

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
    u8 flag;
    u8 gap129[3];
    f32 duration;
    u8 member[1];
};

extern "C" {
void func_00104470(void *, s32);
void func_001043E8(void *, s32, u8);

void func_00441F40(void *);
void func_00109578(void *, s32, s128, Matrix *, s128, void *, s32);

void func_0048FA4C(State *self)
{
    s32 state = -1;
    if (!self->limit && !(self->timer > 0.0f))
        state = self->state;
    switch (state) {
    case -1:
        break;
    case 0:
        self->flag = 0;
        func_00104470(self, 1);
        self->timer = self->duration;
        break;
    case 1: {
        f32 x = self->pos[0];
        if (x < -180.0f) {
            /* matching device: keep both lane references for the update. */
            self->pos[0] = self->pos[0] + self->rate * self->step;
        } else {
            if (self->flag == 1)
                func_001043E8(self, 3, 1);
            s128 dims = m2c_ee_vec4_bits(240.0f, 10.0f, 160.0f, 0.0f);
            Matrix copy, tmp;
            func_00441F40(&tmp);
            /* matching device: construct all four rows by rotating the fixed unit vector. */
            s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
            s128 y = m2c_ee_pcpyud(w, 0);
            s128 xAxis = m2c_ee_prot3w(y);
            s128 z = m2c_ee_prot3w(xAxis);
            tmp.y = y;
            tmp.w = w;
            tmp.x = xAxis;
            tmp.z = z;
            copy = tmp;
            func_00109578(self->member, 1, m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f),
                          &copy, dims, self, 0);
        }
        break;
    }
    }
}
}
