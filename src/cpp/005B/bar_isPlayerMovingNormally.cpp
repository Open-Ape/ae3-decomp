// bar_isPlayerMovingNormally: finds "player" (D_00715B70) through the stage (virtual +8) and returns whether its kind (virtual +0)
// is one of 7, 8, 10, 14, 17, 21, 22 or 34.
#include "game/entity/parts.h"
extern "C" Entity *getPlayer(void);
extern const u128 D_00715B70; /* "player" */
extern "C" int bar_isPlayerMovingNormally(void)
{
    Entity *player = getPlayer();
    if (player) {
        PlayerPart *a = (PlayerPart *)player->query(D_00715B70);
        if (a) {
            switch (a->action()) {
            case 7: case 8: case 10: case 14: case 17: case 21: case 22: case 34:
                return 1;
            }
        }
    }
    return 0;
}
