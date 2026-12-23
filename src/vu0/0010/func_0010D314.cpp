/* matching device: -mvu0-use-vf1-vf31 allows direct access to the constant vector. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU0 unit vector from vf0. */
register v4sf vz asm("vf0");

extern "C" void func_00441F40(void *);

struct Matrix {
    v4si x, y, z;
    v4si w;
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* matching device: inline the identity calculation to avoid a second matrix copy. */
static inline __attribute__((always_inline)) Matrix Identity()
{
    Matrix m;
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = (v4si)r3;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Matrix(m);
}

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    v4si zw;
    /* matching device: pack lane values in the EE register. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: pack lane values in the EE register. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

struct Name { u128 first, second; };
extern "C" Name Octaword_fromText(const char *) throw();

extern "C" void func_0010C6E4(void *);
extern char D_006A3530[];
extern const char D_006B9F98[];

/* Layout inferred from the two constructor entry points. */
struct B_0010D314 {
    void *table;
    char pad[0x3C];
    Name name;
    u128 a, b, c;
    v4si x, y, z, w;
    s16 first, second;
    int count;
};

static inline void initialize(B_0010D314 *self)
{
    func_0010C6E4(self);
    f32 one = 1.0f;
    f32 zero = 0.0f;
    /* matching device: keep the table address in t6 while packing the three vectors. */
    register void *vt asm("t6") = D_006A3530;
    self->table = vt;
    self->b = MakeVec4(zero, one, zero, one);
    self->c = MakeVec4(one, one, one, one);
    self->a = MakeVec4(zero, zero, zero, one);
    func_00441F40(&self->x);
    self->first = -1;
    self->second = -1;
    self->name = Octaword_fromText(D_006B9F98);
    Matrix result = Identity();
    self->x = result.x;
    self->y = result.y;
    self->z = result.z;
    self->w = result.w;
    self->count = 0;
}

extern "C" void func_0010D314(B_0010D314 *self)
{
    initialize(self);
}

extern "C" void func_0010D3DC(B_0010D314 *self)
{
    initialize(self);
}
