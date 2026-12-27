#include "common.h"
#include "game/entity/parts.h"

/* Layouts inferred from the 64-byte argument copy. */

struct Ref {
    Entity *node;
    u8 pad[0x3C];
} __attribute__((aligned(16)));

struct Owner {
    u8 pad0[4];
    u8 ref[8];
    u8 found;
};

extern "C" {
extern const u128 D_006D4AE0; /* "weapon" */
s32 isPlayer(s32);
void *EntityHandle_assign(void *, void *);
void enemy_MonkeyUfo_ParalyzerListener_onHitObject(Owner *self, Ref ref);
}

/* Notes that the paralyzer has caught the player, which makes the UFO choose its laser next, and clears the listener's
 * owner handle. */
void enemy_MonkeyUfo_ParalyzerListener_onHitObject(Owner *self, Ref ref)
{
    if (isPlayer((s32)((WeaponPart *)ref.node->query(D_006D4AE0))->target)) {
        self->found = 1;
    }
    EntityHandle_assign(self->ref, NULL);
}
