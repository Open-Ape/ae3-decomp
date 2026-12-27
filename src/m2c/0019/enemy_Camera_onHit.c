#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 part[5]; } Entry;

s32 zak_kiz_Machine_dispatch(void *, s32);
s32 enemy_isHurtBy(void *);
s32 Debris_launch(void *, s128, s128, f32, f32);
void EnemyDebris_addPiece(void **, s32, s32, s128, s128, s128);
s32 isPlayer(s32);
void *Puppet_getMatrix(void *);
s32 boss_HitHistory_isNew(s32, void *);

/* Records each new hit, applies damage from eligible sources and creates debris if the camera robot runs out of health. */
s32 enemy_Camera_onHit(void *self, void *owner, void **source, s32 unused, Entry *record) {
    /* matching device: keep the subtraction and comparison in f1. */
    register f32 remaining asm("$f1");
    s32 index;
    /* matching device: use t7 for the common return path after both tests. */
    register s32 result asm("t7");
    Entry *slot;
    void *actor;
    void *buffer;
    s32 ok;

    buffer = self + 0xA0;
    ok = boss_HitHistory_isNew((s32)buffer, record);
    result = 0;
    if (ok != 0) {
        index = M2C_FIELD(self, s32 *, 0x320);
        slot = (Entry *)(M2C_FIELD(buffer, u32 *, 0x280) * sizeof(Entry) + (u32)buffer);
        M2C_FIELD(self, s32 *, 0x320) = index == 7 ? 0 : index + 1;
        *slot = *record;
        ok = enemy_isHurtBy(source);
        result = 0;
        if (ok != 0) {
            remaining = M2C_FIELD(self, f32 *, 0x7E0) - M2C_FIELD(record, f32 *, 0x20);
            M2C_FIELD(self, f32 *, 0x7E0) = remaining;
            if (remaining <= 0.0f) {
                actor = M2C_FIELD(self, void **, 0x1C);
                s128 origin = M2C_FIELD(actor, s128 *, 0x50);
                M2C_FIELD(actor, s8 *, 0xA1) = 0;
                EnemyDebris_addPiece((void **)(self + 0x9A0), 0, 0, M2C_FIELD(Puppet_getMatrix(actor), s128 *, 0x30),
                             origin, M2C_FIELD(self, s128 *, 0x70));
                if (isPlayer((s32)source) == 0) {
                    buffer = M2C_FIELD(self, void **, 0x9A0);
                    if (buffer != NULL) {
                        Debris_launch(buffer, M2C_FIELD(record, s128 *, 0),
                                      M2C_FIELD(Puppet_getMatrix(M2C_FIELD(self, void **, 0x1C)), s128 *, 0x30), 0.1f, 1.0f);
                    }
                }
            }
            M2C_FIELD(self, Entry *, 0x330) = *record;
            zak_kiz_Machine_dispatch(owner, 1);
            result = 1;
        }
    }
    return result;
}
