#include "common.h"
#include "m2c_ee_packed.h"

/* func_00165578 takes the position as a one-quadword structure. */
struct Vec4 { s128 q; };
struct Name { s128 lo, hi; };
struct Handle { s16 index, serial; };
struct Effect { u8 pad[0x40]; s128 scale; };
struct Shake { u8 pad[0x10]; s128 offset; s32 active; u8 pad24[0xC]; };
struct Wheel { u8 pad[0x28]; s32 contact; u8 pad2C[0x1E4]; };
struct Self {
    u8 pad[0x30];
    Vec4 pos;
    u8 pad40[0x138];
    s32 difficulty;
    u8 pad17C[0x3C];
    void *model;
    u8 pad1BC[0x134];
    Wheel wheels[4];
    u8 padB30[0x60];
    f32 hitTime;
    bool hit;
    s32 spinState;
    f32 spinAngle;
    f32 spinSpeed;
    s32 hitSide;
    s32 frame;
    s32 health;
    Shake shake;
    u8 padBE0[0x10];
    bool smoking;
    Handle smoke;
    f32 speedScale;
    u8 padBFC[8];
    bool active;
};

extern "C" {
extern f32 D_00635488;
extern s32 D_0064991C;
extern u8 D_00698E48[];
extern const Name D_00719D80, D_00719DA0, D_00719DC0, D_00719DE0;
extern const char D_00719E00[];
void func_002464D0(Shake *);
void *func_002460BC();
void func_002464B0(Shake *, void *, f32, f32);
f32 func_0036F4D4(void *);
s32 func_0036F508(void *, s32, s32);
void *func_0037F3E4(void *);
void func_0026B310(void *, s128, f32);
void func_0026B3A4(void *, s32);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void func_00362178(const Name *);
void Octaword_fromText(Name *, const char *);
void func_00165578(Handle *, const Name *, Vec4);
s32 func_001651E4(Handle *);
Effect *func_001652A8(Handle *);
s128 func_0044BD3C(f32, f32, f32, f32);
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_0035C44C(void *, s32);
}

static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: read the low word of a quadword register as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 magnitude(f32 value)
{
    f32 result;
    /* matching device: preserve the EE absolute-value operation. */
    __asm__("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}
static inline f32 getW(s128 v) { return low(m2c_ee_prot3w(m2c_ee_pcpyud(v, 0))); }
static inline s128 point(s128 p)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p)), p);
}

extern "C" void func_005EC584(Self *self)
{
    Handle handle;
    Name effect;
    Name name;
    Shake *shake = &self->shake;
    func_002464D0(shake);
    if (self->health == 2) {
        if (self->difficulty >= 2 && func_0036F4D4(D_00698E48) < 0.01666666567f)
            func_002464B0(shake, func_002460BC(), 1.0f, 1.0f);
    } else if (self->health < 2) {
        if (!self->smoking) {
            self->smoking = true;
            Octaword_fromText(&name, D_00719E00);
            Handle *smoke = &self->smoke;
            effect = name;
            func_00165578(&handle, &effect, self->pos);
            *smoke = handle;
            if (func_001651E4(smoke))
                func_001652A8(smoke)->scale = func_0044BD3C(5.0f, 5.0f, 5.0f, 1.0f);
        }
        if (func_0036F4D4(D_00698E48) < 0.08333332837f) {
            func_002464B0(shake, func_002460BC(), 1.0f, 1.0f);
            if (self->active) {
                name = D_00719D80;
                s32 sound = func_0036252C(&name, self->pos.q, 64, 64, 0, 0, 0, 1.0f);
                if ((u8)func_0037052C(sound)) {
                    s32 pitch = func_0036F508(D_00698E48, -0xED8, 0x7D0) + 0x1000;
                    func_0035C44C(func_003704E8(sound), pitch);
                }
            }
        }
    }
    if (self->shake.active) {
        s128 offset = self->shake.offset;
        func_0026B310(func_0037F3E4(self->model), point(offset), getW(offset));
    } else {
        func_0026B3A4(func_0037F3E4(self->model), 0);
    }

    self->speedScale = 1.0f;
    switch (self->spinState) {
    case 0:
        self->hitTime += D_00635488;
        self->spinAngle = self->spinSpeed = 0.0f;
        if (self->hit) {
            self->spinSpeed = 0.06283184886f;
            if (D_0064991C == 6)
                self->spinSpeed = 0.1884955466f;
            if (self->hitSide != 0 && self->hitSide != 2)
                self->spinSpeed = -self->spinSpeed;
            func_002464B0(&self->shake, func_002460BC(), 1.0f, 0.1f);
            name = D_00719DA0;
            func_00362178(&name);
            self->hit = false;
            if (--self->health <= 0)
                self->active = false;
            self->spinState = 1;
        }
        break;
    case 1:
        self->spinAngle += self->spinSpeed;
        self->speedScale = 1.6f;
        for (s32 i = 0; i < 2; i++)
{
            u8 *entry = (u8 *)self + i * sizeof(Wheel);
            ((Self *)entry)->wheels[0].contact = 0;
        }
        if (!(self->frame & 7)) {
            name = D_00719DC0;
            func_0036252C(&name, self->pos.q, 64, 64, 0, 0, 0, 1.0f);
        }
        if (magnitude(self->spinAngle) > 6.283185482f) {
            name = D_00719DE0;
            func_0036252C(&name, self->pos.q, 64, 64, 0, 0, 0, 1.0f);
            self->spinState = 0;
            self->spinAngle = self->spinSpeed = 0.0f;
        }
        break;
    }
}
