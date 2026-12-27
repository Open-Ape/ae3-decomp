#include "common.h"

// Builds a frame from a position and a direction: side = up x dir (w cleared), up (0, 1, 0, 0), dir (w = 0),
// position (w = 1).

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

/* v with its w lane set to w (the game's ppacw/prot3w/pcpyld helper). */
static inline v4si SetW(v4si v, f32 w)
{
    v4si u;
    __asm__("ppacw %0,%1,%2" : "=r"(u) : "r"(w), "r"(v));
    u = __builtin_mips5900_prot3w(u);
    return (v4si)__builtin_mips5900_pcpyld((v2di)u, (v2di)v);
}

static inline v4sf Up()
{
    v4sf p;
    __asm__("" : "=j"(p)); /* matching device: p starts undefined (its x/z/w lanes are written below) */
    p = __builtin_mips5900_vsub(13, vz, vz, p);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, p);
}

static inline v4sf Cross(v4sf a, v4sf b) { return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a); }

struct Frame {
    v4sf side;
    v4sf up;
    v4si dir;
    v4si pos;
};

/* Builds the matrix of a point from its position and a direction of view; the direction should be level and of length
 * 1, since nothing is normalized. */
extern "C" void matrix_fromPositionAndDirection(v4si pos, v4si dir, Frame *f)
{
    v4si d = SetW(dir, 0.0f);
    v4sf up = Up();
    v4sf s = Cross(up, (v4sf)d);
    s = __builtin_mips5900_vmulbc(8, vz, vz, 1, s);
    f->side = s;
    f->up = up;
    f->dir = d;
    f->pos = SetW(pos, 1.0f);
}
