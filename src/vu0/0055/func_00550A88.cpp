/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"
#include "mmi.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: vf0 supplies the identity rows and the numerator for the inverse length. */
register v4sf vz asm("vf0");

/* Layout inferred from the node keys and the matrix lookup; names are inferred. */
struct Name { u128 lo, hi; };
struct Matrix { v4sf x, y, z; v4si pos; };
struct Node {
    u8 pad[0x6F4];
    u32 flags;
    u8 gap[4];
    s32 hidden;
};
struct Self { u8 pad[0x70]; Node node; };

extern "C" {
extern s32 D_00635470;
extern const u128 D_007008F0, D_00700940, D_00700970, D_007009A0;
extern const Name D_00700900, D_00700920, D_00700950, D_00700980, D_007009B0;
s32 func_00277D0C(Node *, const Name &, Matrix *);
}

static inline v4si setW(v4si v, f32 w)
{
    v4si t;
    /* matching device: interleave the requested W lane with Z. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (v4si)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

/* matching device: pack the low words of two lanes. */
static inline v4si makeVector(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

static inline void setIdentity(Matrix *m)
{
    v2di zero = (v2di)(__int128_t)0;
    v2di w = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di y = __builtin_mips5900_pcpyud(w, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    m->x = (v4sf)x;
    m->y = (v4sf)y;
    m->z = (v4sf)z;
    m->pos = (v4si)w;
}

static inline void lookup(Node *node, const Name &source, Matrix *out)
{
    Name name = source;
    func_00277D0C(node, name, out);
}

extern "C" s32 func_00550A88(Self *self, u128 key, Matrix *out)
{
    Node *node = &self->node;
    if (D_00635470 != 2 && bool(self->node.hidden & 1)) {
        setIdentity(out);
        out->pos = makeVector(1.0e8f, 1.0e8f, 1.0e8f, 1.0f);
        return 1;
    }
    if (EQ128(key, D_007008F0)) {
        if (node->flags & 0x404000)
            lookup(node, D_00700900, out);
        else
            lookup(node, D_00700920, out);
        return 1;
    }
    if (EQ128(key, D_00700940)) {
        lookup(node, D_00700950, out);
        return 1;
    }
    if (EQ128(key, D_00700970)) {
        lookup(node, D_00700980, out);
        return 1;
    }
    if (EQ128(key, D_007009A0)) {
        lookup(node, D_007009B0, out);
        out->x = normalized(out->x);
        out->y = normalized(out->y);
        out->z = normalized(out->z);
        out->pos = setW(out->pos, 1.0f);
        return 1;
    }
    return 0;
}
