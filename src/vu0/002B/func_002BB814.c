#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: pack W into the high lane, retaining XYZ */
static inline v4si SetW(v4si v, f32 w)
{
    v4si t;
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (v4si)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

/* matching device: VU constant vector */
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

typedef struct {
    v4si point, normal;
    u8 pad[12], hit;
} Result;

typedef struct {
    u8 pad[0x20];
    v4sf start, end;
} Segment;

extern void func_0028FFB0(Result *, v4sf, v4sf, f32, int, int, int);
extern int func_002BB594(v4si, v4si);

static inline v4sf offset(v4sf p, v4sf dir, f32 length)
{
    v4sf d = normalized(dir);
    d = __builtin_mips5900_vmulf(15, d, length, d);
    return __builtin_mips5900_vadd(15, p, d, p);
}

s32 func_002BB814(Segment *s, int mask)
{
    Result a, b;
    int changed = 0;
    v4sf dir = __builtin_mips5900_vsub(15, s->start, s->end, s->start);
    v4sf p = offset(s->end, dir, 2.0f);
    func_0028FFB0(&a, p, s->start, 0.0f, mask, 4, 0);
    if (a.hit) {
        v4si pos = SetW(a.point, 1.0f);
        v4si normal = SetW(a.normal, 0.0f);
        if (func_002BB594(pos, normal)) {
            v4sf delta = __builtin_mips5900_vsub(15, s->end, s->start, s->end);
            v4sf point = (v4sf)SetW(a.point, 1.0f);
            s->start = offset(point, delta, 0.5f);
            changed = 1;
        }
    }
    func_0028FFB0(&b, s->start, p, 0.0f, mask, 4, 0);
    if (b.hit) {
        v4si pos = SetW(b.point, 1.0f);
        v4si normal = SetW(b.normal, 0.0f);
        if (func_002BB594(pos, normal)) {
            v4sf delta = __builtin_mips5900_vsub(15, s->end, s->start, s->end);
            v4sf point = (v4sf)SetW(b.point, 1.0f);
            s->start = offset(point, delta, 0.5f);
            changed = 1;
        }
    }
    return changed;
}
