/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline Vec Scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

/* matching device: the compiler rejects a direct cast of an inlined vector result. */
static inline s128 Bits(Vec v) { return (s128)v; }

struct boss_FTDEMO {
    u8 pad[0x190];
    u8 fired;
    u8 pad191[7];
    u8 anim[0xC88];
};
struct Actor {
    u8 pad[0x60];
    s32 state;
    u8 pad64[8];
    f32 timer;
    u8 pad70[8];
    u8 locked;
    u8 pad79[0x67];
    void *model;
    u8 padE4[12];
    s128 position, direction;
    u8 pad110[0xB0];
    boss_FTDEMO *shell;
    Actor *left, *right;
    u8 pad1CC[0x794];
    u8 smoke[0xE0];
    u8 engine[0xE0];
    u8 siren[0x1E0];
    u8 alarm[0x80];
};

extern "C" {
extern s32 D_00698E48;
void *_Znwj(u32);
s32 func_00108AB8(void);
void func_001043E8(Actor *, s32, u8);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
void func_0010EFE0(void *, const char *);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010D040(void *);
void func_0010D080(void *, s128);
s32 func_0010B37C(void *);
void func_0010BCD0(void);
s32 func_0036F508(void *, s32, s32);
s128 func_00359D08(void);
void boss_FTDEMO_construct(boss_FTDEMO *);
}

/* Drives the launcher: open, smoke, load a shell, eject it, wait. */
extern "C" void func_00455B6C(Actor *self)
{
    s32 state = -1;
    if (!self->locked && !(self->timer > 0.0f))
        state = self->state;
    switch (state) {
    case 0:
        if (!func_00108AB8()) {
            func_001043E8(self, 0, 1);
            return;
        }
        self->shell = 0;
        func_0010EFE0(self->model, "OpenDamage");
        func_0010CD14(self->alarm);
        func_00104470(self, 1);
        func_0010BCD0();
        break;
    case 1:
        if (!func_0036F508(&D_00698E48, 0, 4)) {
            func_0010CD14(self->smoke);
            Vec at = Add(Add((Vec)self->position, Scale((Vec)self->direction, 120.0f)), (Vec)Pack(0.0f, 40.0f, 0.0f, 0.0f));
            func_0010D080(self->smoke, Bits(Add(at, Scale((Vec)func_00359D08(), 20.0f))));
        }
        if (func_001044B8(self, 1) >= 1.0f)
            func_00104470(self, 1);
        break;
    case 2: {
        boss_FTDEMO *shell = (boss_FTDEMO *)_Znwj(sizeof(boss_FTDEMO));
        boss_FTDEMO_construct(shell);
        self->shell = shell;
        func_00104470(self, 1);
        break;
    }
    case 3:
        if ((u8)func_0010B37C(self->shell->anim)) {
            f32 delay = 5.3f;
            func_0010EFE0(self->model, "Eject");
            func_001043E8(self->left, 0, 1);
            func_001043E8(self->right, 0, 1);
            func_00104470(self, 1);
            func_0010CD64(self->engine, delay);
            func_0010CD64(self->siren, delay);
            func_00104470(self, 1);
        }
        break;
    case 4:
        break;
    }
    if (self->shell && self->shell->fired) {
        self->position = Pack(0.0f, 50000.0f, 0.0f, 0.0f);
        func_0010D040(self->siren);
        func_0010D040(self->engine);
    }
}
