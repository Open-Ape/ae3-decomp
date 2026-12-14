#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
#include "m2c_ee_packed.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Self {
    u8 pad0[0x121];
    bool b121;
    u8 pad122[0xEE];
    u128 q210;
    v4sf v220, v230;
    u8 pad240[0xA0];
    s128 axis, pos;
    u8 pad300[0x40];
    v4sf v340;
    u8 pad350[16];
    u128 q360;
    u8 pad370[0x358];
    s64 serial;
    u8 pad6D0[8];
    f32 phase;
    u8 pad6DC[0x18];
    s32 flags;
    u8 pad6F8[0x24];
    f32 timer;
    f32 repeat;
    u8 pad724[8];
    f32 duration, f730, weight;
    u8 pad738[8];
    void (*next)(Self *);
};


extern "C" {
extern const char D_006FDDA0[], D_006FDDB0[];
extern Name D_006FDD60, D_006FDD80;
extern s64 D_006A2F28;
extern f32 D_00635488;
void func_002DD880(Self *);
void func_002DBD70(Self *);
void func_002E4E3C(Self *);
void func_002E4E44(Self *);
s32 func_002E4E98(Self *);
s32 func_00276380(Self *, Name, s32) throw();
s128 *func_00275FF8(Self *);
s32 func_002764E4(Self *);
v4sf *func_00441F70(v4sf *, v4sf *, v4sf *);
f32 func_0054F6A4(Self *, Name, f32, f32) throw();
s32 func_0036252C(const Name &, s128, s32, s32, s32, s32, s32, f32);
void func_00441F40(void *);
}

static inline s64 NextSerial()
{
    return D_006A2F28++;
}

static inline s128 SetW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

extern "C" void func_002DB984(Self *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FDD60, 1.0f, 0);
        self->duration -= D_00635488;
        self->flags &= ~0x20000000;
        self->serial = NextSerial();
        func_002E4E3C(self);
        func_0036252C(Name(D_006FDDA0), self->q210, 64, 64, 0, 0, 0, 1.0f);
    }
    if (self->timer > D_00635488 * 4.0f && self->timer <= D_00635488 * 5.0f)
        func_0036252C(Name(D_006FDDB0), self->q210, 64, 64, 0, 0, 0, 1.0f);
    if (self->timer >= D_00635488 * 8.0f)
        self->flags |= 0x20;
    if (self->timer > D_00635488 * 4.0f && self->timer <= D_00635488 * 12.0f) {
        f32 scale = 1.0f - self->timer / self->duration;
        register v4sf step asm("vf1") = __builtin_mips5900_vmulf(15, self->v220, 0.8f, self->v220);
        step = __builtin_mips5900_vmulf(15, step, scale, step);
        self->v230 = __builtin_mips5900_vadd(15, self->v230, step, self->v230);
    }
    func_002E4E44(self);
    if (self->timer >= D_00635488 * 16.0f) {
        s128 m[4], n[4], tmp[4];
        func_00441F40(m);
        func_00441F40(n);
        s32 index = func_00276380(self, D_006FDD80, 0);
        s128 *base = func_00275FF8(self);
        m[0] = base[0];
        m[1] = base[1];
        m[2] = base[2];
        m[3] = base[3];
        v4sf *bone = (v4sf *)func_002764E4(self) + index * 4;
        func_00441F40(tmp);
        func_00441F70((v4sf *)tmp, (v4sf *)m, bone);
        n[0] = tmp[0];
        n[1] = tmp[1];
        n[2] = tmp[2];
        n[3] = tmp[3];
        self->axis = SetW(self->pos, 10.0f);
        self->pos = SetW(n[3], 4.0f);
        if (self->timer > 0)
            self->flags |= 0x400;
    }
    if (self->flags & 0x800000)
        self->flags |= 0x20;
    self->timer += D_00635488;
    self->flags |= 0x40000;
    if (self->timer >= self->duration) {
        if (func_002E4E98(self)) {
            self->timer = 0;
            self->flags |= 0x10;
            self->next = func_002DBD70;
        } else {
            self->timer = 0;
            self->flags = (self->flags | 0x10) & ~0x08000000;
            self->next = func_002DD880;
        }
    }
}
