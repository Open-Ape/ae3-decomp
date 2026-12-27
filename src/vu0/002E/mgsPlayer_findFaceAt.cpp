#include "common.h"

/* matching device: use VU0 arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the loads: every face has five vectors, the three corners, the normal and one more. */
struct Faces {
    Vec *vectors;
    s32 count;
    /* matching device: copy a corner as one 128-bit integer. */
    u128 corner(s32 face, s32 i) const { return ((u128 *)vectors)[face * 5 + i]; }
};

extern "C" {
void NearWalls_construct(Faces *, Vec, s32, s32, s32, f32);
void _ZdaPv(void *);
s32 mgsPlayer_findFaceAt(Vec *corners, Vec point, Vec normal);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

/* Copies the corners of the face just above a point whose normal agrees with the given one, and returns the number of
 * faces that were found there. */
s32 mgsPlayer_findFaceAt(Vec *corners, Vec point, Vec normal)
{
    u128 *out = (u128 *)corners;
    Faces faces;
    NearWalls_construct(&faces, add(point, scale(normal, 0.05f)), 0, 0, 0, 0.1f);
    for (s32 i = 0; i < faces.count; i++) {
        if (dot(normal, faces.vectors[i * 5 + 3]) < 0.9999f)
            continue;
        out[0] = faces.corner(i, 0);
        out[1] = faces.corner(i, 1);
        out[2] = faces.corner(i, 2);
    }
    s32 count = faces.count;
    if (faces.vectors)
        _ZdaPv(faces.vectors);
    return count;
}
