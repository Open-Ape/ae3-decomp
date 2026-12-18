#include "common.h"
#include "m2c_macros.h"

/* matching device: use VU0 registers and keep the last call before the epilogue. */
typedef float v4sf __attribute__((vector_size(16)));
extern v4sf func_00359D08(void);
extern f32 func_00331948(f32 *);

void func_0035669C(void *self)
{
    s32 done = 1;
    v4sf result;
    if (!(M2C_FIELD(self, f32 *, 0x2B8) <= M2C_FIELD(self, f32 *, 0x2B4)))
        done = 0;

    /* matching device: transfer the zero vector in the branch delay slot. */
    __asm__("qmtc2 $0,%0" : "=j"(result));
    if (!(done & 0xFF)) {
        f32 scale = M2C_FIELD(self, f32 *, 0x2C0);
        v4sf v = func_00359D08();
        result = __builtin_mips5900_vmulf(15, v, scale, v);
    }
    /* matching device: keep one vector register live across both paths. */
    __asm__("" : "+j"(result));
    M2C_FIELD(self, v4sf *, 0x260) = result;
    func_00331948(&M2C_FIELD(self, f32 *, 0x2B4));
}
