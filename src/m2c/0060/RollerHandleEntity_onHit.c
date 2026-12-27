#include "common.h"
#include "m2c_macros.h"
#include "game/entity/RollerHandleEntity.h"

/* Eight entries of five quadwords occupy the 0x280 bytes before the cursor. */
typedef struct { s128 data[5]; } Entry;
typedef struct { u128 a, b; } Name;

Name Octaword_fromText(const char *);
s32 sound_play(const Name *);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
s32 luaParam_getFlag(const char *);
void luaParam_setNamespaceFromEntity(void *);
s32 boss_HitHistory_isNew(void *, Entry *);
void RollerHandleEntity_speedUp(void *, void *);
extern const char D_0071BF68[], D_0071BF80[];

s32 RollerHandleEntity_onHit(RollerHandleEntity *self, void *actor, s32 unused, Entry *entry)
{
    Name name;
    f32 zero;
    void *table = (u8 *)self + 0x220;
    /* matching device: retain the result in t7 for both branch delay slots. */
    register s32 result asm("t7");
    s32 passed = boss_HitHistory_isNew(table, entry);

    result = 0;
    if (passed) {
        s32 index = M2C_FIELD(self, s32 *, 0x4A0);
        Entry *dest = (Entry *)(M2C_FIELD(table, s32 *, 0x280) * sizeof(Entry) + (u32)table);
        M2C_FIELD(self, s32 *, 0x4A0) = index == 7 ? 0 : index + 1;
        *dest = *entry;

        f32 elapsed = Timer_get(&self->hitTime);
        result = 0;
        if (elapsed > 0.05f) {
            self->hitPosition = entry->data[1];
            Timer_set(&zero, 0.0f);
            self->hit = 1;
            self->hitTime = zero;
            RollerHandleEntity_speedUp(self, actor);
            luaParam_setNamespaceFromEntity(self);
            if (luaParam_getFlag(D_0071BF68))
                (*M2C_FIELD(self, void (***)(void *, s32), 0x5C))((u8 *)self + 0x5C, 1);
            name = Octaword_fromText(D_0071BF80);
            sound_play(&name);
            result = 1;
        }
    }
    return result;
}
