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
    u8 pad0[0x11D];
    bool landed;
    u8 pad11E[0x102];
    v4sf v220;
    u8 pad230[0xB0];
    v4sf axis;
    s128 pos;
    u8 pad300[0x3F4];
    s32 flags;
    u8 pad6F8[0x10];
    s32 kind;
    u8 pad70C[0x10];
    f32 timer;
    u8 pad720[12];
    f32 duration;
    u8 pad730[0x10];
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
extern Name D_006FDEE0, D_006FDF00, D_006FDF20, D_006FDF40, D_006FDF60;
extern Name D_006FDF80, D_006FDFA0, D_006FDFC0, D_006FDFE0, D_006FE000;
extern s32 D_00635480;
extern f32 D_00635488;
void func_002DD880(Self *);
s32 func_002E1E20(Self *);
Matrix_00277E6C func_00277E6C(void *, const Name &);
s32 func_002767B8(Self *, Name, s32);
s32 func_00268D10(s32, Name, s32);
}

static inline s128 SetW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline v4sf MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si zw;
    v4si xy;
    /* matching device: lane packs */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

/* Moves the contact sphere to the point and turns its axis along the movement, tilted up. */
static inline void Update(Self *self, s128 point)
{
#ifdef VERSION_SCPS_15096
    self->pos = SetW(point, 5.0f);
#else
    self->pos = SetW(point, self->size * 5.0f);
#endif
    if (self->flags & 0x800000)
        self->axis = MakeVec4(0, 0.2f, 0, 0);
    else
        self->axis = Normalized(__builtin_mips5900_vadd(15, self->v220, MakeVec4(0, 0.2f, 0, 0), self->v220));
    self->flags |= 0x400;
}

extern "C" void func_002DC3D4(Self *self)
{
    if (self->timer == 0) {
        self->landed = false;
        self->timer = D_00635488 * 5.0f;
    }
    if (self->timer <= D_00635488 * 17.0f && func_002E1E20(self)) {
        if (self->kind == 2) {
            func_002767B8(self, D_006FDEE0, 1);
            func_00268D10(self->attachment, D_006FDF00, 1);
        }
        return;
    }
#ifdef VERSION_SCPS_15096
    if (D_00635488 * 16.0f <= self->timer && self->timer < D_00635488 * 17.0f) {
        Matrix_00277E6C m = func_00277E6C(self, Name(D_006FDF20));
        Update(self, m.r[3]);
        func_002767B8(self, D_006FDF40, 0);
        func_00268D10(self->attachment, D_006FDF60, 0);
    }
#else
    if (D_00635480 == 1) {
        if (D_00635488 * 13.0f <= self->timer && self->timer < D_00635488 * 14.0f) {
            Matrix_00277E6C m = func_00277E6C(self, Name(D_006FDF20));
            Update(self, m.r[3]);
            func_002767B8(self, D_006FDF40, 0);
            func_00268D10(self->attachment, D_006FDF60, 0);
        }
    } else {
        if (D_00635488 * 16.0f <= self->timer && self->timer < D_00635488 * 17.0f) {
            Matrix_00277E6C m = func_00277E6C(self, Name(D_006FDF80));
            Update(self, m.r[3]);
            func_002767B8(self, D_006FDFA0, 0);
            func_00268D10(self->attachment, D_006FDFC0, 0);
        }
    }
#endif
    self->timer += D_00635488;
    self->flags |= 0x20;
    if (self->duration <= self->timer) {
        self->timer = 0;
        self->flags |= 0x10;
        self->next = func_002DD880;
        if (self->kind == 2) {
            func_002767B8(self, D_006FDFE0, 1);
            func_00268D10(self->attachment, D_006FE000, 1);
        }
    }
}
