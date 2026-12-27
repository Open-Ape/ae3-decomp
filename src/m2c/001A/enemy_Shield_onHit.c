#include "common.h"
#include "m2c_macros.h"

/* Each ring entry is copied as five aligned quadwords. */
typedef struct { s128 data[5]; } Entry;
typedef struct { s128 lo, hi; } Name;

/* matching device: order the effect name loads after the body pointer load. */
extern volatile Name D_006D3940;

s32 boss_HitHistory_isNew(s32, void *);
s32 enemy_isHurtBy(void *);
s32 shi_shield_playSound(void *, s128, f32);
s32 shield_Machine_dispatch(void *, s32);

/* Records new hits and reports success only for a new damaging hit, which triggers the metal impact sound and damage
 * event. */
s32 enemy_Shield_onHit(void *self, void *actor, void *arg2, s32 arg3, Entry *entry)
{
    Name name;
    void *table = self + 0x30;
    /* matching device: keep the result in t7 for the two branch delay slots. */
    register s32 result asm("t7");
    s32 passed = boss_HitHistory_isNew((s32)table, entry);

    result = 0;
    if (passed) {
        s32 index = M2C_FIELD(self, s32 *, 0x2B0);
        /* matching device: load the cursor relative to each base and add the byte offset first. */
        Entry *dest = (Entry *)(M2C_FIELD(table, s32 *, 0x280) * sizeof(Entry) + (u32)table);
        M2C_FIELD(self, s32 *, 0x2B0) = index == 7 ? 0 : index + 1;
        *dest = *entry;

        passed = enemy_isHurtBy(arg2);
        result = 0;
        if (passed) {
            /* matching device: load the body into t5 before copying the name. */
            register void *body asm("t5") = M2C_FIELD(self, void *volatile *, 0xC);
            s128 pos = M2C_FIELD(body, s128 *, 0x40);
            name = D_006D3940;
            shi_shield_playSound(&name, pos, 1.0f);
            M2C_FIELD(self, Entry *, 0x2C0) = *entry;
            shield_Machine_dispatch(actor, 1);
            result = 1;
        }
    }
    return result;
}
