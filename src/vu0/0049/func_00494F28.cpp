#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 enables the position clamp and vf0. */
register Vec unit asm("vf0");
struct Matrix { s128 x, y, z, w; };

/* Fields inferred from state dispatch, the position clamp and the model call. */
struct Actor {
    u8 gap[0x60];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[8];
    u8 blocked;
    u8 gap79[3];
    f32 duration;
    u8 gap80[0x60];
    u8 *model;
    u8 gapE4[12];
    Vec position;
    u8 gap100[0x5C];
    void *handle;
    u8 gap160[0x2DB0 - 0x160];
    s32 volumeCount;
};

static inline Vec clampPosition(Vec position, Vec &raised)
{
    Vec lower = (Vec)m2c_ee_vec4_bits(-70.0f, 0.0f, -40.0f, 0.0f);
    Vec upper = (Vec)m2c_ee_vec4_bits(70.0f, 0.0f, 40.0f, 0.0f);
    raised = __builtin_mips5900_vmax(15, position, lower, position);
    return __builtin_mips5900_vmini(15, raised, upper, raised);
}

extern "C" {
void func_001043E8(Actor *, s32, u8);
void func_00104470(Actor *, s32);
void func_00105618();
void func_00105634();
void func_00108A08(f32);
bool func_00108AB8();
void func_00109578(s32 *, s32, s128, Matrix *, s128, Actor *, s32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010B094(void *, u8);
void func_0010B1F0(s32);
void func_0010BC58();
void func_0010BCD0();
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010EFE0(u8 *, const char *);
void func_0020AD90(s32 *, s32, s32, s32, s32);
void Entity_kill(void *);
void entities_killKinds(s32);
s32 func_0026CC60();
void func_0026CDE0(f32);
void func_0026CE64(f32);
void func_00441F40(void *);
extern const char D_006C3288[];

void func_00494F28(Actor *p)
{
    s32 mask;
    Matrix copy, tmp;
    u8 *base = (u8 *)p;
    s32 state = -1;
    if (!p->blocked && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case -1:
        break;
    case 0:
        if (!func_00108AB8()) {
            func_001043E8(p, 0, 1);
            return;
        }
        func_0026CDE0(0.8f);
        func_00105618();
        func_0010BCD0();
        func_0010A73C(base + 0x26D0, 1);
        func_0010A744(base + 0x26D0, 1);
        p->duration = 0.2f;
        func_00104470(p, 1);
        func_0010EFE0(p->model, D_006C3288);
        func_0010CD14(base + 0x10C0);
        func_0010CD14(base + 0x1D70);
        if (p->handle) {
            Entity_kill(p->handle);
            p->handle = 0;
        }
        func_0010CD64(base + 0x24F0, 0.5f);
        func_0010CD14(base + 0x2470);
        func_0010B094(base + 0x470, 1);
        func_00108A08(0.2f);
        func_0010B1F0(0);
        p->delay = 1.0f;
        break;
    case 1: {
        Vec raised;
        /* matching device: pin the result and keep the lower clamp live through the store. */
        register Vec out asm("vf2") = clampPosition(p->position, raised);
        asm("sqc2 %1,%0" : "=m"(p->position) : "j"(out), "j"(raised));
        func_0026CE64(0.5f);
        func_00105634();
        func_0010BC58();
        /* matching device: load the bit index before the address of the mask. */
        register s32 bit asm("a1") = 4;
        asm("" : : "r"(bit));
        func_0020AD90(&mask, bit, 0, 0, 0);
        entities_killKinds(mask);
        func_00104470(p, 1);
        break;
    }
    case 2: {
        Vec raised;
        /* matching device: pin the result and keep the lower clamp live through the store. */
        register Vec out asm("vf1") = clampPosition(p->position, raised);
        asm("sqc2 %1,%0" : "=m"(p->position) : "j"(out), "j"(raised));
        break;
    }
    }
    if (!func_0026CC60()) {
        s128 size = m2c_ee_vec4_bits(40.0f, 30.0f, 40.0f, 0.0f);
        func_00441F40(&tmp);
        /* matching device: form the four matrix rows by rotating the unit vector. */
        s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
        s128 y = m2c_ee_pcpyud(w, 0);
        s128 x = m2c_ee_prot3w(y);
        s128 z = m2c_ee_prot3w(x);
        tmp.y = y;
        tmp.w = w;
        tmp.x = x;
        tmp.z = z;
        copy = tmp;
        func_00109578(&p->volumeCount, 8, (s128)p->position, &copy, size, p, 0);
    }
}
}
