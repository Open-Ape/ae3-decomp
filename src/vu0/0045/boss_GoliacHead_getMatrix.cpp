#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the masked VU0 moves. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU0 constant register. */
register v4sf vz asm("vf0");

struct Matrix {
    u128 x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" void func_00441F40(Matrix *);

static inline Matrix Translate(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    /* matching device: pin the input to vf2 and reserve vf1 for the two masked moves.
       Together they replace all four lanes before the row is read. */
    register v4sf xyz asm("vf2") = (v4sf)t;
    register v4sf w asm("vf1");
    asm("" : "=j"(w));
    w = __builtin_mips5900_vmove(7, xyz, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.y = (u128)r1;
    m.w = (u128)w;
    m.x = (u128)r0;
    m.z = (u128)r2;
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
    /* matching device: pack the scalar pairs separately before combining the four lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 Raised(u128 base, f32 height)
{
    v4sf v = (v4sf)base;
    v4sf delta = (v4sf)Pack(0.0f, height, 0.0f);
    return (u128)__builtin_mips5900_vadd(15, v, delta, v);
}

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* The state, handle and position are inferred from field accesses. */
struct boss_GoliacHead {
    u8 pad[0x58];
    s32 state;
    u8 gap[0x84];
    char *handle;
    u128 position;
    u8 gap100[0x70];
    f32 value;
};

extern "C" {
extern v4si D_006BAF90;
extern const char *D_006304AC, *D_006304B0;
extern const char D_006BAF78[];
Vec4 func_00108830(void);
s32 func_0010F894(char *);
Matrix func_00105710(s32, const char *);

s32 boss_GoliacHead_getMatrix(boss_GoliacHead *p, v4si key, Matrix *out)
{
    if (Equal(key, D_006BAF90)) {
        if (p->value > 0.0f) {
            if (func_00108830()[0] > 0.0f)
                *out = func_00105710(func_0010F894(p->handle), D_006304AC);
            else
                *out = func_00105710(func_0010F894(p->handle), D_006304B0);
        } else {
            *out = Translate(Raised(p->position, 60.0f));
        }
        if (p->state == 6)
            *out = func_00105710(func_0010F894(p->handle), D_006BAF78);
        return 1;
    }
    return 0;
}
}
