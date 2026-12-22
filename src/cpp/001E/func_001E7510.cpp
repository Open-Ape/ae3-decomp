// func_001E7510: void. The vector passed on is a temporary of a class with a destructor, so the call to
// func_001E7614 is followed by a cleanup and is not a tail call (retail: jal, then the epilogue).
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* low word of a 128-bit value as float: sll x,x,0, mtc1 (as src/vu0/0010/func_001062DC.c) */
static inline f32 GetX(v4si v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

struct Vec {
    v4si v;
    Vec(f32 x, f32 y, f32 z, f32 w)
    {
        v4si xy, zw;
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        v = __builtin_mips5900_ppacw(zw, xy);
    }
    ~Vec() {}
    operator v4si() const { return v; }
};

extern "C" {
extern s32 D_00649DC4;
#ifdef VERSION_SCPS_15096
void func_001E7614(void *self, v4si v) throw();
#else
u8 func_001E7614(void *self, v4si v, s32 flag) throw();
#endif
void func_001E7510(void *self, v4si v);
}

void func_001E7510(void *self, v4si v)
{
#ifdef VERSION_SCPS_15096
    func_001E7614(self, Vec(512.0f * GetX(v), (f32)D_00649DC4 * GetX(__builtin_mips5900_prot3w(v)), 0.0f, 0.0f));
#else
    func_001E7614(self, Vec(512.0f * GetX(v), (f32)D_00649DC4 * GetX(__builtin_mips5900_prot3w(v)), 0.0f, 0.0f), 1);
#endif
}
