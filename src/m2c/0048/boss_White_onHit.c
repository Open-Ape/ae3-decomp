#include "common.h"
#include "m2c_macros.h"

s32 func_0044BE58(s32, void *);
void func_0010CD14(void **);
void func_0010EFE0(u8 *, const char *);
extern char D_006C22F8[];

/* Each entry in the inferred ring occupies five quadwords. */
typedef struct { s128 data[5]; } Entry;

/* matching device: preserve the byte test through an inline predicate. */
static inline _Bool isEnabled(void *self)
{
    return M2C_FIELD(self, u32 *, 0x4C) < 2U;
}

s32 boss_White_onHit(void *self, s32 arg1, s32 arg2, Entry *source)
{
    Entry *ring = self + 0x190;
    if (!isEnabled(self))
        return 0;
    if (!func_0044BE58((s32)ring, source))
        return 0;
    s32 index = M2C_FIELD(self, s32 *, 0x410);
    Entry *dest = (Entry *)(M2C_FIELD(ring, s32 *, 0x280) * 0x50 + (s32)ring);
    M2C_FIELD(self, s32 *, 0x410) = index == 7 ? 0 : index + 1;
    *dest = *source;
    func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006C22F8);
    func_0010CD14(self + 0x500);
    return 1;
}
