#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
#include "m2c_ee_packed.h"
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
};

struct Self {
    u8 pad0[0x121];
    bool b121;
    u8 pad122[0xEE];
    u128 q210;
    v4sf v220, v230;
    u8 pad240[0xA0];
    v4sf axis;
    s128 pos;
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
#ifdef VERSION_SCPS_15096
    u8 pad744[0x10];
#else
    u8 pad744[12];
    f32 size;
    u8 pad754[8];
#endif
    s32 attachment;
};


extern "C" {
extern const char D_006FDEB8[];
extern Name D_006FE040, D_006FE060, D_006FE080, D_006FE0A0, D_006FE0C0;
extern Name D_006FE0E0, D_006FE100, D_006FE120, D_006FE140;
extern Name D_006FE160, D_006FE180, D_006FE1A0, D_006FE1C0;
extern s32 D_00635480;
extern f32 D_00635488;
void func_002DFEC8(Self *);
f32 func_0054F6A4(Self *, Name, f32, f32) throw();
s32 func_0036252C(const Name &, s128, s32, s32, s32, s32, s32, f32);
Matrix_00277E6C func_00277E6C(void *, const Name &);
s32 func_002767B8(Self *, Name, s32);
s32 func_00268D10(s32, Name, s32);
}

static inline s128 SetW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline void update(Self *self, s128 point)
{
    v4sf zero = __builtin_mips5900_vsub(15, vz, vz, zero);
    v4sf dir = __builtin_mips5900_vsub(15, zero, self->v220, zero);
    v4sf bias = (v4sf)m2c_ee_vec4_bits(0.f, 0.8f, 0.f, 0.f);
    dir = __builtin_mips5900_vadd(15, dir, bias, dir);
#ifdef VERSION_SCPS_15096
    self->pos = SetW(point, 3.f);
#else
    self->pos = SetW(point, self->size * 3.f);
#endif
    self->axis = normalized(dir);
    self->flags |= 0x400;
}

extern "C" void func_002DC7F4(Self *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FE040, 1.f, 0);
        self->duration -= D_00635488;
        func_002767B8(self, D_006FE060, 0);
        func_00268D10(self->attachment, D_006FE080, 0);
        func_002767B8(self, D_006FE0A0, 1);
        func_00268D10(self->attachment, D_006FE0C0, 1);
    }
    self->flags |= 0x122;
    if (D_00635488 * 10.f <= self->timer && self->timer < D_00635488 * 11.f)
        func_0036252C(Name(D_006FDEB8), self->q210, 64, 64, 0, 0, 0, 1.f);
    if (D_00635488 * 18.f <= self->timer && self->timer < D_00635488 * 19.f)
        func_0036252C(Name(D_006FDEB8), self->q210, 64, 64, 0, 0, 0, 1.f);
#ifdef VERSION_SCPS_15096
    if (D_00635488 * 21.f <= self->timer && self->timer < D_00635488 * 22.f) {
        Matrix_00277E6C m = func_00277E6C(self, Name(D_006FE0E0));
        update(self, m.r[3]);
        func_002767B8(self, D_006FE100, 0);
        func_00268D10(self->attachment, D_006FE120, 0);
    }
#else
    if (D_00635480 == 1) {
        if (D_00635488 * 19.f <= self->timer && self->timer < D_00635488 * 20.f) {
            Matrix_00277E6C m = func_00277E6C(self, Name(D_006FE0E0));
            update(self, m.r[3]);
            func_002767B8(self, D_006FE100, 0);
            func_00268D10(self->attachment, D_006FE120, 0);
        }
    } else {
        if (D_00635488 * 21.f <= self->timer && self->timer < D_00635488 * 22.f) {
            Matrix_00277E6C m = func_00277E6C(self, Name(D_006FE140));
            update(self, m.r[3]);
            func_002767B8(self, D_006FE160, 0);
            func_00268D10(self->attachment, D_006FE180, 0);
        }
    }
#endif
    self->timer += D_00635488;
    if (self->duration <= self->timer) {
        self->q210 = self->q360;
        self->flags |= 0x10;
        self->next = func_002DFEC8;
        self->timer = 0;
        func_002767B8(self, D_006FE1A0, 1);
        func_00268D10(self->attachment, D_006FE1C0, 1);
    }
}
