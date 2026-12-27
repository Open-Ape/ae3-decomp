/* matching device: -Os -G0 -mvu0-use-vf1-vf31 --param max-pending-list-length=1 for the EE instruction schedule. */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"
typedef struct { s128 lo, hi; } Name;
typedef float Vec __attribute__((vector_size(16)));

extern const char D_0071C6A8[];
extern s32 D_006496FC;
Name Octaword_fromText(const char *);
void *stage_getAreaName(void);
u128 getPlayerPosition(void);
void tmpEntity_create(s128);

/* Only in the test area test_fujita_a: puts a test object 20 units beside the player whenever a certain button is
 * pressed. */
void testObjects_createInFujitaArea(void)
{
    Name name = Octaword_fromText(D_0071C6A8);
    Name *current = stage_getAreaName();
    /* matching device: compare both packed halves with the EE name helper. */
    s32 match = 0;
    if (sameName(name.lo, current->lo))
        match = sameName(name.hi, current->hi) != 0;
    if ((u8)match && (D_006496FC & 0x8000)) {
        Vec v = (Vec)getPlayerPosition();
        /* matching device: pack the constant Z displacement. */
        s128 xx = m2c_ee_ppacw_bits(0.0f, 0.0f);
        s128 yw = m2c_ee_ppacw_bits(0.0f, -20.0f);
        Vec delta = (Vec)m2c_ee_ppacw(yw, xx);
        tmpEntity_create((s128)__builtin_mips5900_vadd(15, v, delta, v));
    }
}
