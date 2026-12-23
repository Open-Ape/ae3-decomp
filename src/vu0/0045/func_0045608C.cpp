/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

static inline Vec Scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec Normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* matching device: the compiler rejects a direct cast of an inlined vector result. */
static inline s128 Bits(Vec v) { return (s128)v; }

static inline f32 Larger(f32 a, f32 b)
{
    f32 r;
    /* matching device: max.s with the result in a register of its own. */
    asm("max.s %0,%1,%2" : "=&f"(r) : "f"(a), "f"(b));
    return r;
}

struct Name { u8 text[0x20]; };
struct Matrix { Vec row[4]; };
struct Tank {
    u8 pad[0x5C];
    s32 kind, state;
    u8 pad64[8];
    f32 timer;
    u8 pad70[4];
    s32 step;
    u8 locked;
    u8 pad79[0x67];
    void *model;
    u8 padE4[12];
    s128 position, direction;
    u8 pad110[0x10];
    f32 dt;
    u8 pad124[0x92];
    u8 aiming, fired;
    u8 pad1B8[0x90];
    f32 turnY, turnX, interval;
    u8 pad254[0xA2C];
    u8 alarm[0x4F0];
    s32 count;
    f32 scale, reload;
};

extern "C" {
void func_00104470(Tank *, s32);
void func_0010EFE0(void *, const char *);
void func_0010CD14(void *);
void *func_0010F894(void *);
Matrix func_001092E0(void *, const char *);
s128 func_00108830();
Name Octaword_fromText(const char *);
void *BulletEntity_006AEAB8_create(const Name &, const char *, s128, s128, void *);
s128 func_001063BC(s128);
s128 func_00106AF0(s128, s128, f32);
s128 func_0010694C(s128, s128, f32);
}

/* Turns the twin-cannon tank toward the player and fires both barrels when they are loaded. */
extern "C" void func_0045608C(Tank *self)
{
    s32 state = -1;
    if (!self->locked && !(self->timer > 0.0f))
        state = self->state;
    switch (state) {
    case 0:
        self->count = 0;
        self->scale = 1.0f;
        if (self->kind != 5) {
            func_0010EFE0(self->model, "Taiki");
            func_00104470(self, 1);
        } else {
            func_0010EFE0(self->model, "Reboot");
            func_0010CD14(self->alarm);
            func_00104470(self, 1);
            self->locked = 1;
            self->step = 0;
        }
        break;
    case 1:
        self->direction = func_00106AF0(self->direction, func_001063BC(self->position), self->turnY);
        self->direction = func_0010694C(self->direction, func_001063BC(self->position), self->turnX);
        break;
    case 2:
        break;
    }
    if (self->reload != 0.0f)
        self->reload = Larger(self->reload - self->dt, 0.0f);
    if (self->aiming == 1) {
        if (self->reload == 0.0f) {
            Matrix right = func_001092E0(func_0010F894(self->model), "jnt_head_gunR");
            s128 aim = Bits(Normalize(Sub((Vec)func_00108830(), right.row[3])));
            s128 muzzle = Bits(Add(right.row[3], Scale((Vec)self->direction, 20.0f)));
            BulletEntity_006AEAB8_create(Octaword_fromText("goli_cannon"), "goli_cannon2", muzzle, aim, self);
            Matrix left = func_001092E0(func_0010F894(self->model), "jnt_head_gunL");
            aim = Bits(Normalize(Sub((Vec)func_00108830(), left.row[3])));
            muzzle = Bits(Add(left.row[3], Scale((Vec)self->direction, 20.0f)));
            BulletEntity_006AEAB8_create(Octaword_fromText("goli_cannon"), "goli_cannon2", muzzle, aim, self);
            self->reload = self->interval;
            if (!self->fired)
                self->fired = 1;
        } else {
            self->reload = self->reload - self->dt;
        }
    } else {
        self->reload = self->interval;
    }
}
