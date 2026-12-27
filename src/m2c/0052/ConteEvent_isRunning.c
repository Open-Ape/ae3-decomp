#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void entities_setRunningKinds(s32);
void *getPlayer(void);
M2C_UNK effects_setEnabled(M2C_UNK);
M2C_UNK music_fadeTo(f32, f32);
extern s128 D_006EFA80; /* Tells whether the film shoot still runs; at its end it lets the objects and the player go on and brings the volume
 * back. */
/* "player" */

s32 ConteEvent_isRunning(void *arg0) {
    s32 var_v0;
    Entity *player;
    PlayerPart *playerPart;

    var_v0 = 1;
    if (M2C_FIELD(arg0, u8 *, 8) == 0) {
        entities_setRunningKinds(-1);
        player = getPlayer();
        playerPart = player->vtable->query(player, D_006EFA80);
        playerPart->vtable->hold(playerPart, 0, 0);
        effects_setEnabled(1);
        music_fadeTo(1.0f, 0.33f);
        var_v0 = 0;
    }
    return var_v0;
}
