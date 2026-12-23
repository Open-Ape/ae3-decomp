#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

f32 func_001044B8(void *, s32);
s32 func_001651E4(void *);
void func_00165220(u16 *);
void Entity_kill(void *);
void *ExploadeEntity_create(s32, s32, s128, s128, s32);
void Octaword_fromText(void *, const char *);
extern char D_006B8408[];
extern char D_006B91D0[];

/* The two quadwords at sp+0x20 are inferred to hold a name. */
void func_0044CCB4(void *self)
{
    /* matching device: reserve the first 32 bytes of the frame. */
    u128 slots[2];
    s128 name[2];
    s128 direction;
    u16 *handle = self + 0x214;

    if (func_001044B8(self, 1) > M2C_FIELD(self, f32 *, 0x210) - 0.25f) {
        if (func_001651E4(handle))
            func_00165220(handle);
    }
    if (M2C_FIELD(self, f32 *, 0x210) < func_001044B8(self, 1)) {
        /* matching device: pack the scalar bit patterns before joining the two halves. */
        s128 xy = m2c_ee_ppacw_bits(0x3F800000, 0);
        s128 zw = m2c_ee_ppacw_bits(0, 0);
        direction = m2c_ee_ppacw(zw, xy);
        Octaword_fromText(name, D_006B8408);
        ExploadeEntity_create((s32)name, (s32)D_006B91D0, M2C_FIELD(self, s128 *, 0xF0), direction, (s32)self);
        Entity_kill(self);
    }
}
