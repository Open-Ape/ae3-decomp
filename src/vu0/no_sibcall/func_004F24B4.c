#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

void func_00468E24(void *, u128);

/* passes the unit z axis (0, 0, 1, 0) */
void func_004F24B4(u8 *self)
{
    v4sf v;
    v = __builtin_mips5900_vsub(11, vz, vz, v);
    v = __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
    func_00468E24(self + 0x10, (u128)v);
}
