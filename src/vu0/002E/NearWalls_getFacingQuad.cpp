/* Finds the horizontal extent of the faces that point along a direction, spans it from the lowest to the highest
   corner, and projects the four corners of that quad onto the plane through a point. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and the VU0 constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Layout inferred from the loads and the callers. */
struct Buffer {
    Vec *data; /* five vectors per face: three corners, the normal, one unused here */
    s32 count;
};
/* matching device: an array member keeps the extreme corners in memory. */
struct Corner { Vec v[1]; };

extern "C" {
extern const f32 D_006FFD78, D_006FFD7C; /* lowest and highest float */
void NearWalls_getFacingQuad(Vec *out, Buffer *buffer, Vec dir, Vec pos);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v) { return getX((Vec)m2c_ee_prot3w((s128)v)); }
static inline f32 getZ(Vec v) { return getX((Vec)m2c_ee_pcpyud((s128)v, 0)); }

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return getX(__builtin_mips5900_vaddbc(15, d, d, 4, d));
}

static inline Vec unitX()
{
    Vec v;
    /* matching device: v starts undefined; its lanes are written below. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(14, vz, vz, v);
    return __builtin_mips5900_vaddbc(1, vz, vz, 8, v);
}

static inline Vec pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack XY before ZW. */
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return (Vec)m2c_ee_ppacw(zw, xy);
}

static inline Vec setY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: insert the new Y above X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline bool greater(f32 a, f32 b) { return a > b; }
static inline bool less(f32 a, f32 b) { return a < b; }

void NearWalls_getFacingQuad(Vec *out, Buffer *buffer, Vec dir, Vec pos)
{
    Corner maxX, minX, maxZ, minZ;
    maxX.v[0] = pack(D_006FFD78, 0, 0, 0);
    minX.v[0] = pack(D_006FFD7C, 0, 0, 0);
    maxZ.v[0] = pack(0, 0, D_006FFD78, 0);
    minZ.v[0] = pack(0, 0, D_006FFD7C, 0);
    f32 bottom = D_006FFD7C;
    f32 top = D_006FFD78;

    for (s32 i = 0; i < buffer->count; i++) {
        if (dot(buffer->data[i * 5 + 3], dir) < 0.99f)
            continue;
        for (s32 j = 0; j < 3; j++) {
            Vec v = buffer->data[i * 5 + j];
            f32 x = getX(v);
            f32 y = getY(v);
            f32 z = getZ(v);
            if (greater(x, getX(maxX.v[0])))
                maxX.v[0] = v;
            if (less(x, getX(minX.v[0])))
                minX.v[0] = v;
            if (greater(z, getZ(maxZ.v[0])))
                maxZ.v[0] = v;
            if (less(z, getZ(minZ.v[0])))
                minZ.v[0] = v;
            top = top >? y;
            bottom = bottom <? y;
        }
    }
    /* A quad facing along X is spanned by the Z extremes instead. */
    if (__builtin_fabsf(dot(dir, unitX())) > 0.9999f) {
        maxX = maxZ;
        minX = minZ;
    }
    out[0] = setY((s128)maxX.v[0], top);
    out[1] = setY((s128)maxX.v[0], bottom);
    out[2] = setY((s128)minX.v[0], top);
    out[3] = setY((s128)minX.v[0], bottom);
    for (s32 i = 0; i < 4; i++) {
        /* matching device: hold the offset along the normal in vf2. */
        register Vec offset asm("vf2") = scale(dir, dot(dir, sub(out[i], pos)));
        asm("" : "+j"(offset));
        out[i] = sub(out[i], offset);
    }
}
