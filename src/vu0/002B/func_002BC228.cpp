/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: vf0 supplies the numerator for the inverse length. */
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

static inline float lane(v4sf v)
{
    float f;
    /* matching device: isolate the low word of a vector. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline v4sf set_y(v4sf v, float y)
{
    v4si xy;
    /* matching device: replace Y and keep the X lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    v2di zw = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4sf)__builtin_mips5900_pcpyld(zw, (v2di)xy);
}

static inline v4sf cross(v4sf a, v4sf b)
{
    v4sf p = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, vz, vz, 1, p);
}

static inline v4sf pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: build each scalar pair for the final interleave. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: z and w use the low word of each register. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

/* Inferred from the matrix lookup, position stores and model flags. */
struct Name { u128 lo, hi; };
struct Matrix { v4si x, y; v4sf z; v4si pos; };
struct Output {
    u8 pad[0x20];
    v4sf start, end;
    u8 gap[0x32];
    u16 active;
};
struct Owner {
    u8 pad[0x210];
    v4sf position, direction;
    u8 gap[0x4C4];
    u32 flags;
#ifdef VERSION_SCPS_15096
    u8 gap6F8[0x60];
#else
    u8 gap6F8[0x68];
#endif
    void *model;
};

extern "C" {
extern const Name D_006F8ED0, D_006F8EF0;
Output *func_002BD32C(s32);
void func_00441F40(Matrix *);
void *func_00268AA4(void *);
s32 func_002564AC(void *, const Name &, Matrix *);
s32 func_00277D0C(Owner *, const Name &, Matrix *);
s32 func_002BB814(Output *, s32);
}

extern "C" void func_002BC228(Owner *self, s32 index)
{
    Output *out = func_002BD32C(index);
    if (!out->active)
        return;
    if (self->flags & 0x800000) {
        Matrix m;
        func_00441F40(&m);
        Name key;
        v4sf direction;
        if (self->flags & 0x2000) {
            key = D_006F8ED0;
            func_002564AC(func_00268AA4(self->model), key, &m);
            direction = m.z;
        } else {
            key = D_006F8EF0;
            func_00277D0C(self, key, &m);
            v4sf up1, up2;
            /* matching device: reserve distinct destinations for the two pairs of masked writes. */
            asm("" : "=j"(up1), "=j"(up2));
            up1 = __builtin_mips5900_vsub(13, vz, vz, up1);
            up1 = __builtin_mips5900_vaddbc(2, vz, vz, 8, up1);
            up2 = __builtin_mips5900_vsub(13, vz, vz, up2);
            up2 = __builtin_mips5900_vaddbc(2, vz, vz, 8, up2);
            direction = normalized(cross(up2, cross(self->direction, up1)));
        }

        f32 height = lane((v4sf)__builtin_mips5900_prot3w(m.pos));
        v4sf base = set_y(self->position, height + 1.0f);
        v4sf point = __builtin_mips5900_vadd(15, base, m.z, base);
        if (self->flags & 0x4000) {
            v4sf delta = __builtin_mips5900_vmulf(15, m.z, 2.0f, m.z);
            base = set_y(self->position, height + 4.2f);
            point = __builtin_mips5900_vsub(15, base, delta, base);
        }
        out->end = point;
        v4sf back = __builtin_mips5900_vmulf(15, direction, 40.0f, direction);
        out->start = __builtin_mips5900_vsub(15, point, back, point);
    } else {
        v4sf direction = normalized(pack(0, 1.2f, -3, 0));
        v4sf upOffset = pack(0, 10, 0, 0);
        v4sf point = __builtin_mips5900_vadd(15, self->position, upOffset, upOffset);
        out->end = point;
        v4sf delta = __builtin_mips5900_vmulf(15, direction, 10.0f, direction);
        out->start = __builtin_mips5900_vadd(15, point, delta, point);
    }
    func_002BB814(out, 0);
}
