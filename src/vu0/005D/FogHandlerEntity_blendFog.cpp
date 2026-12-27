#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Quat { f32 x, y, z, w; };
struct Frame {
    Vec position;
    Quat rotation;
};
/* The rotation is stored as x, z, y, w. */
struct Key {
    u8 pad[0x20];
    f32 x, y, z;
    struct { f32 x, z, y, w; } rotation;
};
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
/* matching device: ppacw reads the float bits directly, without a move to an integer first. */
static inline Vec pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}
/* matching device: takes the low lane from the 128-bit register. */
static inline f32 low(v4si v)
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline Vec vec(const Quat &q) { return pack(q.x, q.y, q.z, q.w); }
static inline void load(Frame &f, const Key *k)
{
    f.position = pack(k->x, k->y, k->z, 0.0f);
    f.rotation.x = k->rotation.x;
    f.rotation.y = k->rotation.y;
    f.rotation.z = k->rotation.z;
    f.rotation.w = k->rotation.w;
}

/* Mixes the colour and the four values of two fogs, 0 for the first and 1 for the second; called in each update once
 * both fogs are found. */
extern "C" Frame FogHandlerEntity_blendFog(void *, const Key *from, const Key *to, f32 t)
{
    Frame a, b;
    load(a, from);
    load(b, to);
    f32 s = 1.0f - t;
    Frame r;
    v4si v = (v4si)add(scale(vec(a.rotation), s), scale(vec(b.rotation), t));
    r.rotation.x = low(v);
    r.rotation.y = low(__builtin_mips5900_prot3w(v));
    v4si hi = (v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(__int128_t)0);
    r.rotation.z = low(hi);
    r.rotation.w = low(__builtin_mips5900_prot3w(hi));
    r.position = add(scale(a.position, s), scale(b.position, t));
    return r;
}
