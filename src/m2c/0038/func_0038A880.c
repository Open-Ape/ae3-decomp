// Sets the vector at 0x80 to (x, 0, 0, 0), then clears and rebuilds the object's state.
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    register v4si xy asm("$14"); /* matching device: register pin */
    v4si zw;
    register f32 xr asm("$14") = x; /* matching device: register pin */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(xr));

    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z), "r"(xy)); /* matching device: ordering operand */
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct {
    u8 pad0[0x80];
    v4si f80;
} Obj_0038A880;

void func_0038A798(Obj_0038A880 *);
void func_0038A658(Obj_0038A880 *);

static inline __attribute__((always_inline)) void Reset(Obj_0038A880 *self, f32 x)
{
    self->f80 = Vec4(x, 0.0f, 0.0f, 0.0f);
    func_0038A798(self);
    func_0038A658(self);
}

void func_0038A880(Obj_0038A880 *self, f32 x)
{
    Reset(self, x);
}

/* identical copy */
void func_0038A8C0(Obj_0038A880 *self, f32 x)
{
    Reset(self, x);
}
