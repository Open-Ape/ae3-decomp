#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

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
extern const char D_006FDD30[], D_006FDD40[];
extern Name D_006FDCD0, D_006FDCF0, D_006FDD10;
extern s64 D_006A2F28;
extern f32 D_00635488;
void func_002DED88(Self *);
void func_002DB984(Self *);
void func_002DD880(Self *);
void func_002E4E3C(Self *);
void func_002E4E44(Self *);
s32 func_002E4E98(Self *);
s32 func_002E1E20(Self *);
f32 func_0054F6A4(Self *, Name, f32, f32) throw();
s32 func_0036252C(const Name &, s128, s32, s32, s32, s32, s32, f32);
void func_00441F40(void *);
Matrix_00277E6C func_00277E6C(void *, const Name &);
}

static inline s64 NextSerial()
{
    return D_006A2F28++;
}

static inline s128 SetW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

extern "C" void func_002DB5E4(Self *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FDCD0, 1.0f, 0);
        self->duration -= D_00635488;
        self->repeat = 0;
        self->flags |= 0x08000000;
        self->flags &= ~0x20000000;
        func_002E4E3C(self);
        self->serial = NextSerial();
        func_0036252C(Name(D_006FDD30), self->q210, 64, 64, 0, 0, 0, 1.0f);
        func_0036252C(Name(D_006FDD40), self->q210, 64, 64, 0, 0, 0, 1.0f);
    }
    self->flags |= 0x40000;
    if (!func_002E1E20(self)) {
        void (*next)(Self *);
        if (self->flags & 0x10000000) {
            self->timer = 0;
            self->flags |= 0x10;
            next = func_002DED88;
        } else {
            self->timer += D_00635488;
            v4sf step = __builtin_mips5900_vmulf(15, self->v220, 0.1f, self->v220);
            self->v230 = __builtin_mips5900_vadd(15, self->v230, step, self->v230);
            func_002E4E44(self);
            if (self->flags & 0x800000)
                self->flags |= 0x20;
            s128 m[4], n[4];
            func_00441F40(m);
            func_00441F40(n);
            {
                const Matrix_00277E6C &tmp = func_00277E6C(self, Name(D_006FDCF0));
                m[0] = tmp.r[0];
                m[1] = tmp.r[1];
                m[2] = tmp.r[2];
                m[3] = tmp.r[3];
            }
            {
                const Matrix_00277E6C &other = func_00277E6C(self, Name(D_006FDD10));
                n[0] = other.r[0];
                n[1] = other.r[1];
                n[2] = other.r[2];
                n[3] = other.r[3];
            }
            self->pos = SetW(m[3], 2.0f);
            self->axis = SetW(n[3], 4.0f);
            self->flags |= 0x400;
            if (self->timer >= self->duration) {
                if (func_002E4E98(self)) {
                    self->next = func_002DB984;
                    self->timer = 0;
                    self->flags |= 0x10;
                    return;
                } else if (self->phase >= 1.f && self->repeat < 2.f) {
                    self->timer = D_00635488;
                    self->repeat += 1.f;
                    func_0036252C(Name(D_006FDD30), self->q210, 64, 64, 0, 0, 0, 1.0f);
                    return;
                } else {
                    self->timer = 0;
                    self->flags = (self->flags | 0x10) & ~0x08000000;
                    next = func_002DD880;
                }
            } else {
                return;
            }
        }
        self->next = next;
    }
}
