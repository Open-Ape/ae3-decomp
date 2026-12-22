/* matching device: enable VU0 vector builtins with -mvu0-use-vf1-vf31. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU0 constant register. */
register v4sf vz asm("vf0");

struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m) {
        x = m.x; y = m.y; z = m.z; w = m.w;
        return *this;
    }
};

extern "C" void func_00441F40(Matrix *);

static inline Matrix Translate(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    v4sf w;
    /* matching device: the second masked move sets w before any lane is read. */
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Matrix(m);
}

static inline s32 Equal(v4si a, v4si b)
{
    v4si bits = __builtin_mips5900_pceqw(a, b);
    s32 result;
    /* matching device: reduce the four lane masks to a single result. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

static inline u128 Pack(f32 x, f32 y, f32 z)
{
    v4si xy, zw;
    /* matching device: pack the low word of each scalar. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the z and zero lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 Raised(u128 base, f32 height)
{
    v4sf v = (v4sf)base;
    v4sf delta = (v4sf)Pack(0.0f, height, 0.0f);
    return (u128)__builtin_mips5900_vadd(15, v, delta, v);
}

/* Layout inferred from the field offsets and VU loads. */
struct Object {
#ifdef VERSION_SCPS_15096
    u8 pad[0x58];
#else
    u8 pad[0x68];
#endif
    s32 state;
    u8 gap[0x94];
    u128 position;
    v4sf direction;
};

extern "C" v4si D_006B9240;

extern "C" s32 func_0044583C(Object *p, v4si key, Matrix *out)
{
    if (Equal(key, D_006B9240)) {
        if (p->state != 16) {
            v4sf base = (v4sf)Raised(p->position, 15.0f);
            v4sf step = __builtin_mips5900_vmulf(15, p->direction, 3.0f, p->direction);
            *out = Translate((u128)__builtin_mips5900_vadd(15, base, step, base));
        } else {
            *out = Translate(Raised(p->position, 5.0f));
        }
        return 1;
    }
    return 0;
}
