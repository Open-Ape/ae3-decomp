#include "common.h"
#include "m2c_macros.h"

/* Each ring entry is copied as five aligned quadwords. */
typedef struct { s128 data[5]; } Entry;
s32 boss_HitHistory_isNew(s32, void *);
s32 enemy_isHurtBy(void *);
s32 zak_gen_Machine_dispatch(void *, s32);

/* Returns 0 for a repeated hit and 1 for a new one, triggering damage or destruction only if the source can hurt the
 * generator. */
s32 GroundGenerator_onHit(void *self, void *actor, void *arg2, s32 arg3, Entry *entry)
{
    void *table = self + 0x70;
    /* matching device: keep the result in t7 for the two branch delay slots. */
    register s32 result asm("t7");
    s32 passed = boss_HitHistory_isNew((s32)table, entry);

    result = 0;
    if (passed) {
        s32 index = M2C_FIELD(self, s32 *, 0x2F0);
        /* matching device: load the cursor relative to each base and add the byte offset first. */
        Entry *dest = (Entry *)(M2C_FIELD(table, s32 *, 0x280) * sizeof(Entry) + (u32)table);
        M2C_FIELD(self, s32 *, 0x2F0) = index == 7 ? 0 : index + 1;
        *dest = *entry;

        passed = enemy_isHurtBy(arg2);
        result = 1;
        if (passed) {
            M2C_FIELD(self, Entry *, 0x300) = *entry;
            asm("" : "+r"(entry) : "m"(M2C_FIELD(self, Entry *, 0x300)));
            f32 remaining = M2C_FIELD(self, f32 *, 0x50C) - M2C_FIELD(entry, f32 *, 0x20);
            M2C_FIELD(self, f32 *, 0x50C) = remaining;
            if (remaining <= 0.0f) zak_gen_Machine_dispatch(actor, 2); else zak_gen_Machine_dispatch(actor, 1);
            result = 1;
        }
    }
    return result;
}
