/* matching device: -mvu0-use-vf1-vf31 for vector operations and -fforce-addr to base the matrix rows on the object. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 (the constant 0, 0, 0, 1 row) read as a global register variable. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the X and Y words first. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the Z and W words separately. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Rows;
struct Matrix {
    u128 r[4];
    Matrix();
    Matrix &operator=(const Rows &m);
};

extern "C" {
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
}
struct Rows {
    u128 x;
    v4si y;
    u128 z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
inline Matrix &Matrix::operator=(const Rows &m)
{
    r[0] = (u128)m.x;
    r[1] = (u128)m.y;
    r[2] = (u128)m.z;
    r[3] = (u128)m.w;
    return *this;
}
extern "C" void Matrix_construct(Rows *);

static inline Rows Translate(u128 t)
{
    Rows m;
    Matrix_construct(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    /* The axis variable is reused for the Z row. */
    u128 axis = (u128)vz;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)axis));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    axis = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.w = w;
    m.y = (v4si)r1;
    m.x = r0;
    m.z = axis;
    return Rows(m);
}

static inline Matrix operator*(const Matrix &a, const Rows &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, (const Matrix *)&b);
    return r;
}

inline Matrix::Matrix() { Matrix_construct((Rows *)this); }


static inline v4sf Transform(const Matrix &a, v4sf p)
{
    v4sf x = (v4sf)a.r[0];
    v4sf y = (v4sf)a.r[1];
    v4sf z = (v4sf)a.r[2];
    v4sf w = (v4sf)a.r[3];
    v4sf v = __builtin_mips5900_vmulbc(15, x, p, 1, x);
    v = __builtin_mips5900_vmaddbc(15, v, y, p, 2, y);
    v = __builtin_mips5900_vmaddbc(15, v, z, p, 4, z);
    return __builtin_mips5900_vmaddbc(15, v, w, p, 8, w);
}

struct VehicleEntity_tank {
    u8 pad[0x950];
    Matrix base, result;
    u8 pad9D0[0x64];
    bool fA34;
    s32 fA38;
    u8 padA3C[0xD4];
    void *handle;
    u8 padB14[12];
    v4sf point;
};

extern "C" {
void vehicle_playLeavingSounds(VehicleEntity_tank *);
void vehicle_playRideSmoke(VehicleEntity_tank *, v4sf);
void sound_stop(void *, s32);
}

extern "C" void VehicleEntity_tank_onLeave(VehicleEntity_tank *p)
{
    vehicle_playLeavingSounds(p);
    Matrix result = p->base * Translate(MakeVec4(0.0f, 10.0f, 0.0f, 0.0f));
    v4sf point = Transform(p->base, p->point);
    p->fA34 = 0;
    p->result = result;
    p->fA38 = 1;
    vehicle_playRideSmoke(p, point);
    sound_stop(p->handle, 1);
}
