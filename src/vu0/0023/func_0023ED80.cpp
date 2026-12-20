/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

struct Lane {
    v4si *p;
    s32 index;

    Lane(v4si *v, int i) : p(v), index(i) {}

    void set(f32 bits) const {
        v4si old = *p;
        v2di mask, word;
        int shift = 16 - index * 4;
        /* matching device: build a mask with only its low word set. */
        __asm__("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask) : "r"(shift));
        /* matching device: keep the midpoint store ahead of the lane index store. */
        __asm__("pand %0,%1,%2" : "=r"(word) : "r"(bits), "r"(mask), "m"(*p));
        /* matching device: preserve the three nops and rotate both operands by the same byte count. */
        __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
                : "+r"(word), "+r"(mask) : "r"(shift));
        mask = __builtin_mips5900_pnor(mask, (v2di)(s128)0);
        *p = (v4si)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)old, mask), word);
    }
};

extern "C" f32 func_004748AC(v4sf, v4sf);

/* Inferred from the midpoint and half the distance between the endpoints. */
extern "C" void func_0023ED80(v4si *obj)
{
    v4sf a = (v4sf)obj[1], b = (v4sf)obj[2];
    v4sf sum = __builtin_mips5900_vadd(15, b, a, b);
    v4sf delta = __builtin_mips5900_vsub(15, b, a, b);
    v4si midpoint = (v4si)__builtin_mips5900_vmulf(15, sum, 0.5f, sum);
    f32 distance = __builtin_sqrtf(func_004748AC(delta, delta));

    /* matching device: transfer the radius to t4 before inserting it into W. */
    register f32 radius asm("t4") = distance * 0.5f;
    asm("" : "+r"(radius));

    struct Sphere {
        v4si center;
        Lane w;
        Sphere(v4si v) : center(v), w(&center, 3) {}
    };
    Sphere sphere(midpoint);
    sphere.w.set(radius);
    obj[0] = sphere.center;
}
