#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((vector_size(16)));

/* matching device: extract the high lane into t6 */
static inline f32 GetW(v4si v)
{
    register f32 f asm("t6");
    v2di high = __builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0);
    v4si t = __builtin_mips5900_prot3w((v4si)high);
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* matching device: pack float pairs by their low words */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct VectorOwner {
    u8 pad[0x20];
    v4si v;
};

/* The wrapper dereferences the first argument and forwards both
 * vectors and their owner to func_0023A194. */
extern "C" void func_0023990C(s32 *, v4si *, const v4si &, VectorOwner *);

extern "C" void func_00241338(VectorOwner *o, s32 *handle)
{
    v4si tmp;
    VectorOwner *ptr = o;
    f32 w = GetW(o->v);

    tmp = Vec4(w, w, w, 0.0f);
    func_0023990C(handle, &ptr->v, tmp, ptr);
}
