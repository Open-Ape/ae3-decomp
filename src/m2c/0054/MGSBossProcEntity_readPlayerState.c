#include "common.h"
#include "game/entity/parts.h"
#include "game/entity/MGSBossProcEntity.h"

extern s32 getPlayer(void);
typedef struct Entry Entry;
typedef struct Key Key;
extern Entry *entities_find(const Key *);
extern void Entity_kill(void *);
extern s128 D_006F9B80; /* Looks up the boss and the present state of the player before each update; returns 0 when the fight cannot be updated. */
/* "player" */

s32 MGSBossProcEntity_readPlayerState(MGSBossProcEntity *self)
{
    /* matching device: keep the result in t6 across the shared exit. */
    register s32 result asm("t6");
    Entity *player = (Entity *)getPlayer();
    u32 *entry = (u32 *)entities_find((const Key *)(&self->targetName));
    self->target = entry;
    if (!entry) {
        Entity_kill(self);
        result = 0;
    } else {
        s32 ok = entry[0x4C / 4] < 2;
        /* matching device: retain the byte mask on the comparison. */
        __asm__("" : "+r"(ok));
        result = 0;

        if (ok & 0xFF) {
            PlayerPart *playerPart = player->vtable->query(player, D_006F9B80);
            result = 0;

            if (playerPart) {
                self->playerState = playerPart->vtable->action(playerPart);
                result = 1;
            }
        }
    }
    /* matching device: make the final t6 value available to the epilogue. */
    __asm__("" : "+r"(result));
    return result;
}
