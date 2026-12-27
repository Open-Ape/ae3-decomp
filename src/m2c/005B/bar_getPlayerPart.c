#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **getPlayer();
extern M2C_UNK (*ButtonTrigger_vtable)(void *, M2C_UNK);
extern s128 D_00715AD0; /* Returns the part of the player that remembers which pole he holds, or 0 if there is no player. */
/* "bar_interface" */

void *bar_getPlayerPart(void) {
    Entity *player;
    void *var_t7;

    player = getPlayer();
    var_t7 = NULL;
    if (player != NULL) {
        var_t7 = player->vtable->query(player, D_00715AD0);
    }
    return var_t7;
}
