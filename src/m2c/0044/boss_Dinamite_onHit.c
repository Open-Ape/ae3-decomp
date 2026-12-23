#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

s32 func_0044BE58(s32, void *);
void Entity_kill(void *);
void *ExploadeEntity_create(s32, s32, s128, s128, s32);
void Octaword_fromText(void *, const char *);
extern char D_006B8408[];
extern char D_006B91D0[];

/* Each entry in the inferred ring occupies five quadwords. */
typedef struct { s128 data[5]; } Entry;

/* matching device: preserve the byte test through an inline predicate. */
static inline _Bool isEnabled(void *self)
{
    return M2C_FIELD(self, u32 *, 0x4C) < 2U;
}

s32 boss_Dinamite_onHit(void *self, s32 arg1, s32 arg2, Entry *source)
{
    /* matching device: reserve the stack space before the name. */
    u128 slots[2];
    s128 name[2];
    Entry *ring = self + 0x2F0;
    if (!isEnabled(self))
        return 0;
    if (!func_0044BE58((s32)ring, source))
        return 0;
    s32 index = M2C_FIELD(self, s32 *, 0x570);
    Entry *dest = (Entry *)(M2C_FIELD(ring, s32 *, 0x280) * 0x50 + (s32)ring);
    M2C_FIELD(self, s32 *, 0x570) = index == 7 ? 0 : index + 1;
    *dest = *source;
    /* matching device: pack the bit patterns for the unit direction. */
    s128 xy = m2c_ee_ppacw_bits(0x3F800000, 0);
    s128 zw = m2c_ee_ppacw_bits(0, 0);
    s128 direction = m2c_ee_ppacw(zw, xy);
    Octaword_fromText(name, D_006B8408);
    ExploadeEntity_create((s32)name, (s32)D_006B91D0, M2C_FIELD(self, s128 *, 0xF0), direction, (s32)self);
    Entity_kill(self);
    return 1;
}
