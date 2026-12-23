/* matching device: -Os -G0 -mvu0-use-vf1-vf31 --param max-pending-list-length=1 for the EE instruction schedule. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "mmi.h"
typedef struct { s128 lo, hi; } Name;
typedef float Vec __attribute__((vector_size(16)));

extern const char D_0071C6A8[];
extern s32 D_006496FC;
Name Octaword_fromText(const char *);
void *func_00207F78(void);
u128 func_0037A948(void);
void tmpEntity_create(s128);

void func_00382A6C(void)
{
    Name name = Octaword_fromText(D_0071C6A8);
    Name *current = func_00207F78();
    /* matching device: compare both packed halves with the EE name helper. */
    s32 match = 0;
    if (EQ128(name.lo, current->lo))
        match = EQ128(name.hi, current->hi) != 0;
    if ((u8)match && (D_006496FC & 0x8000)) {
        Vec v = (Vec)func_0037A948();
        /* matching device: pack the constant Z displacement. */
        s128 xx = m2c_ee_ppacw_bits(0.0f, 0.0f);
        s128 yw = m2c_ee_ppacw_bits(0.0f, -20.0f);
        Vec delta = (Vec)m2c_ee_ppacw(yw, xx);
        tmpEntity_create((s128)__builtin_mips5900_vadd(15, v, delta, v));
    }
}
