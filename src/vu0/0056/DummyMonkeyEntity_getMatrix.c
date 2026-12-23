#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
extern s128 D_00706DA0;
void func_00317610(s128, s128, void *);

s32 DummyMonkeyEntity_getMatrix(void *self, s128 key, void *frame)
{
    if (m2c_ee_eq128(key, D_00706DA0)) {
        register Vec unit asm("vf0"); /* matching device: VU0 constant */
        Vec up = __builtin_mips5900_vsub(13, unit, unit, up);
        Vec *p = (Vec *)((u8 *)self + 0x150);
        up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
        up = __builtin_mips5900_vmulf(15, up, 5.0f, up);
        func_00317610((s128)__builtin_mips5900_vadd(15, *p, up, *p), (s128)p[1], frame);
        return 1;
    }
    return 0;
}
